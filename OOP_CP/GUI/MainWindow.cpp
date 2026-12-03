#include "MainWindow.h"
#include "GuiHelpers.h"

using namespace guihelpers;

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent), shop(DiscountPolicy::load(POLICY_FILE)) {
    shop.initialize();
    setWindowTitle("Retail Billing System | OOP Course Project");
    resize(920, 690);
    setMinimumSize(820, 650);
    setStyleSheet(R"(
        QMainWindow, QWidget { background: #F5F7FA; color: #293B4C; font-size: 13px; }
        QLabel#heading { font-size: 21px; font-weight: 600; color: #2A4056; }
        QLabel#muted { color: #718397; }
        QFrame#menuPanel { background: #FFFFFF; border: 1px solid #DFE6ED;
            border-radius: 10px; }
        QPushButton { background: #FFFFFF; color: #3B566E; border: 1px solid #D6E1EB;
            border-radius: 6px; padding: 8px 13px; }
        QPushButton:hover { background: #EDF4FA; border-color: #BAD0E3; }
        QPushButton:pressed { background: #DCECF9; }
        QPushButton#primary { background: #6289AC; color: white; border-color: #6289AC;
            font-weight: 600; }
        QPushButton#primary:hover { background: #52799D; }
        QPushButton#menuOption { background: #FFFFFF; border: 1px solid #E0E8EF;
            text-align: left; padding-left: 18px; font-size: 14px; }
        QPushButton#menuOption:hover { background: #EAF3FB; border-color: #C9DBEC; }
        QTableWidget { background: #FFFFFF; border: 1px solid #DFE6ED;
            border-radius: 6px; gridline-color: #ECF0F3;
            selection-background-color: #DCECF9; selection-color: #20384F; }
        QHeaderView::section { background: #EAF1F8; color: #3C5B77;
            padding: 8px; border: none; font-weight: 600; }
        QLineEdit, QSpinBox, QDoubleSpinBox, QComboBox, QTextEdit {
            background: #FFFFFF; color: #293B4C; border: 1px solid #D1DEEA;
            border-radius: 5px; padding: 6px; }
    )");

    pages = new QStackedWidget;
    pages->addWidget(makeWelcomePage());       // 0
    pages->addWidget(makeCustomerMenuPage());  // 1
    pages->addWidget(makeOwnerMenuPage());     // 2
    pages->addWidget(makeCataloguePage());     // 3
    pages->addWidget(makeCheckoutPage());      // 4
    pages->addWidget(makeInventoryPage());     // 5
    pages->addWidget(makeMembersPage());       // 6
    pages->addWidget(makeTransactionsPage());  // 7
    setCentralWidget(pages);
    pages->setCurrentIndex(0);
}

QWidget* MainWindow::makeWelcomePage() {
    auto* page = new QWidget;
    auto* root = new QVBoxLayout(page);
    root->setContentsMargins(50, 35, 50, 35);
    root->addStretch(1);
    auto* title = heading("Retail Billing System");
    title->setAlignment(Qt::AlignCenter);
    root->addWidget(title);
    auto* subtitle = new QLabel("Dynamic Pricing & Discount Rule Engine");
    subtitle->setObjectName("muted");
    subtitle->setAlignment(Qt::AlignCenter);
    root->addWidget(subtitle);
    root->addSpacing(22);

    auto* panel = new QFrame;
    panel->setObjectName("menuPanel");
    panel->setFixedWidth(440);
    auto* menu = new QVBoxLayout(panel);
    menu->setContentsMargins(22, 22, 22, 22);
    menu->setSpacing(10);
    menuOption(page, menu, 1, "Customer", [this] { openCustomer(); });
    menuOption(page, menu, 2, "Shop Owner", [this] { openOwner(); });
    menuOption(page, menu, 0, "Exit", [this] { close(); });
    root->addWidget(panel, 0, Qt::AlignHCenter);
    root->addStretch(2);
    return page;
}

QWidget* MainWindow::makeCustomerMenuPage() {
    auto ui = operationPage("Customer Menu", "Main Menu", [this] { pages->setCurrentIndex(0); });
    auto* panel = new QFrame;
    panel->setObjectName("menuPanel");
    panel->setFixedWidth(470);
    auto* menu = new QVBoxLayout(panel);
    menu->setContentsMargins(20, 20, 20, 20);
    menu->setSpacing(10);
    menuOption(ui.widget, menu, 1, "View Catalogue", [this] {
        refreshProducts(); pages->setCurrentIndex(3);
    });
    menuOption(ui.widget, menu, 2, "Create Bill", [this] {
        refreshProducts(); refreshCart(); pages->setCurrentIndex(4);
    });
    menuOption(ui.widget, menu, 0, "Back", [this] { pages->setCurrentIndex(0); });
    ui.body->addStretch();
    ui.body->addWidget(panel, 0, Qt::AlignHCenter);
    ui.body->addStretch();
    return ui.widget;
}

void MainWindow::openCustomer() {
    pages->setCurrentIndex(1);
}

void MainWindow::openOwner() {
    for (int attempts = 0; attempts < 3; ++attempts) {
        bool ok = false;
        const QString pin = QInputDialog::getText(this, "Shop Owner", "Owner PIN:",
                                                   QLineEdit::Password, {}, &ok);
        if (!ok) return;
        if (pin.toStdString() == DEMO_OWNER_PIN) {
            pages->setCurrentIndex(2);
            return;
        }
        QMessageBox::warning(this, "Incorrect PIN", "Please try again.");
    }
    QMessageBox::warning(this, "Access denied", "Three incorrect attempts.");
}

void MainWindow::refreshProducts() {
    const auto& products = shop.products.getProducts();
    auto load = [&](QTableWidget* table) {
        table->setRowCount(static_cast<int>(products.size()));
        for (int i = 0; i < static_cast<int>(products.size()); ++i) {
            const Product& p = products[i];
            cell(table, i, 0, QString::number(p.getProductId()), p.getProductId());
            cell(table, i, 1, q(p.getName()));
            cell(table, i, 2, q(p.getCategory()));
            cell(table, i, 3, money(p.getPrice()));
            cell(table, i, 4, QString::number(p.getStockQuantity()));
        }
    };
    load(catalogue);
    load(checkoutProducts);
    load(ownerProducts);
}

int MainWindow::selectedId(QTableWidget* table) const {
    const int row = table->currentRow();
    if (row < 0 || !table->item(row, 0)) return -1;
    return table->item(row, 0)->data(Qt::UserRole).toInt();
}

QWidget* MainWindow::makeTransactionsPage() {
    auto ui = operationPage("Transaction History", "Shop Owner Menu", [this] { pages->setCurrentIndex(2); });
    ownerTransactions = new QTableWidget;
    configureTable(ownerTransactions, {"Date", "Customer", "Type", "Subtotal", "Discount", "Paid", "Items"});
    ui.body->addWidget(ownerTransactions);
    auto* refresh = button("Refresh");
    ui.body->addWidget(refresh, 0, Qt::AlignLeft);
    connect(refresh, &QPushButton::clicked, this, [this] { refreshTransactions(); });
    return ui.widget;
}

void MainWindow::openOwnerInventory(int mode) {
    inventoryMode = mode;
    inventoryHeading->setText(mode == 0 ? "View Products" : mode == 1 ? "Update Stock" : "Delete Product");
    inventoryAction->setVisible(mode != 0);
    inventoryAction->setText(mode == 1 ? "Update Selected Stock" : "Delete Selected Product");
    refreshProducts();
    pages->setCurrentIndex(5);
}
