#include "MainWindow.h"
#include "GuiHelpers.h"

using namespace guihelpers;

QWidget* MainWindow::makeOwnerMenuPage() {
    auto ui = operationPage("Shop Owner Menu", "Main Menu", [this] { pages->setCurrentIndex(0); });
    auto* panel = new QFrame;
    panel->setObjectName("menuPanel");
    panel->setFixedWidth(490);
    auto* menu = new QVBoxLayout(panel);
    menu->setContentsMargins(18, 18, 18, 18);
    menu->setSpacing(6);
    menuOption(ui.widget, menu, 1, "View Products", [this] { openOwnerInventory(0); });
    menuOption(ui.widget, menu, 2, "Add Product", [this] { addProduct(); });
    menuOption(ui.widget, menu, 3, "Update Stock", [this] { openOwnerInventory(1); });
    menuOption(ui.widget, menu, 4, "Delete Product", [this] { openOwnerInventory(2); });
    menuOption(ui.widget, menu, 5, "View Members", [this] { openOwnerMembers(false); });
    menuOption(ui.widget, menu, 6, "Register Member", [this] { registerMember(); });
    menuOption(ui.widget, menu, 7, "Activate / Deactivate Membership", [this] { openOwnerMembers(true); });
    menuOption(ui.widget, menu, 8, "Transaction History", [this] {
        refreshTransactions(); pages->setCurrentIndex(7);
    });
    menuOption(ui.widget, menu, 0, "Back", [this] { pages->setCurrentIndex(0); });
    ui.body->addStretch();
    ui.body->addWidget(panel, 0, Qt::AlignHCenter);
    ui.body->addStretch();
    return ui.widget;
}

QWidget* MainWindow::makeMembersPage() {
    auto ui = operationPage("Members", "Shop Owner Menu", [this] { pages->setCurrentIndex(2); });
    memberHeading = ui.widget->findChild<QLabel*>("heading");
    ownerMembers = new QTableWidget;
    configureTable(ownerMembers, {"Membership #", "Name", "Email", "Status"});
    ui.body->addWidget(ownerMembers);
    memberAction = button("Change Selected Membership Status", true);
    ui.body->addWidget(memberAction, 0, Qt::AlignLeft);
    connect(memberAction, &QPushButton::clicked, this, [this] { toggleMembership(); });
    return ui.widget;
}

void MainWindow::openOwnerMembers(bool editStatus) {
    memberHeading->setText(editStatus ? "Activate / Deactivate Membership" : "View Members");
    memberAction->setVisible(editStatus);
    refreshMembers();
    pages->setCurrentIndex(6);
}

void MainWindow::refreshMembers() {
    const auto& members = shop.members.getCustomers();
    ownerMembers->setRowCount(static_cast<int>(members.size()));
    for (int i = 0; i < static_cast<int>(members.size()); ++i) {
        const Customer& m = members[i];
        cell(ownerMembers, i, 0, QString::number(m.getCustomerId()), m.getCustomerId());
        cell(ownerMembers, i, 1, q(m.getName()));
        cell(ownerMembers, i, 2, q(m.getEmail()));
        cell(ownerMembers, i, 3, m.isActive() ? "Active" : "Inactive");
    }
}

std::optional<Customer> MainWindow::askCustomer() {
    QDialog dialog(this);
    dialog.setWindowTitle("Customer & Membership");
    auto* outer = new QVBoxLayout(&dialog);
    outer->addWidget(new QLabel("Enter buyer details before generating the bill."));
    auto* form = new QFormLayout;
    auto* name = new QLineEdit;
    name->setPlaceholderText("Walk-in Customer (optional)");
    auto* isMember = new QCheckBox("I am a registered Premium member");
    auto* number = new QSpinBox;
    number->setRange(1, 1000000);
    number->setEnabled(false);
    form->addRow("Customer name:", name);
    form->addRow("Membership:", isMember);
    form->addRow("Membership number:", number);
    outer->addLayout(form);
    auto* actions = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
    actions->button(QDialogButtonBox::Ok)->setText("Continue to bill");
    outer->addWidget(actions);
    std::optional<Customer> result;
    connect(isMember, &QCheckBox::toggled, number, &QSpinBox::setEnabled);
    connect(actions, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
    connect(actions, &QDialogButtonBox::accepted, &dialog, [&] {
        try {
            if (isMember->isChecked()) {
                const Customer* member = shop.members.findCustomer(number->value());
                if (!member || !member->isActive()) {
                    QMessageBox::warning(&dialog, "Membership not verified",
                                         "Membership number not found or currently inactive.\n"
                                         "Check your number or untick Premium to continue normally.");
                    return;
                }
                result.emplace(*member);
            } else {
                const QString typed = name->text().trimmed();
                result.emplace(0, typed.isEmpty() ? "Walk-in Customer" : typed.toStdString(),
                               "", "Regular");
            }
            dialog.accept();
        } catch (const std::exception& error) { warning(&dialog, error); }
    });
    if (dialog.exec() != QDialog::Accepted) return std::nullopt;
    return result;
}

void MainWindow::registerMember() {
    QDialog dialog(this);
    dialog.setWindowTitle("Register Premium Member");
    auto* layout = new QVBoxLayout(&dialog);
    auto* form = new QFormLayout;
    auto* id = new QSpinBox;
    id->setRange(1, 1000000);
    auto* name = new QLineEdit;
    auto* email = new QLineEdit;
    form->addRow("Membership number:", id);
    form->addRow("Member name:", name);
    form->addRow("Member email:", email);
    layout->addLayout(form);
    auto* actions = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
    layout->addWidget(actions);
    connect(actions, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(actions, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
    if (dialog.exec() != QDialog::Accepted) return;
    try {
        if (shop.members.findCustomer(id->value()))
            throw std::invalid_argument("Membership number already exists.");
        Customer newMember(id->value(), name->text().trimmed().toStdString(),
                           email->text().trimmed().toStdString(), "Premium", true);
        CustomerManager backup = shop.members;
        shop.members.addCustomer(newMember);
        try { shop.files.saveMembers(shop.members, MEMBER_FILE); }
        catch (...) { shop.members = backup; throw; }
        refreshMembers();
        QMessageBox::information(this, "Registered", "Premium member saved successfully.");
    } catch (const std::exception& error) { warning(this, error); }
}

void MainWindow::toggleMembership() {
    Customer* member = shop.members.findCustomer(selectedId(ownerMembers));
    if (!member) {
        QMessageBox::information(this, "Choose a member", "Select a member row first.");
        return;
    }
    const bool next = !member->isActive();
    if (QMessageBox::question(this, "Membership Status", "Change " + q(member->getName())
                              + " to " + (next ? "Active" : "Inactive") + "?") != QMessageBox::Yes) return;
    CustomerManager backup = shop.members;
    try {
        member->setActive(next);
        shop.files.saveMembers(shop.members, MEMBER_FILE);
        refreshMembers();
    } catch (const std::exception& error) {
        shop.members = backup;
        warning(this, error);
    }
}
