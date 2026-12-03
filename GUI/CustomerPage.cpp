#include "MainWindow.h"
#include "GuiHelpers.h"

using namespace guihelpers;

QWidget* MainWindow::makeCataloguePage() {
    auto ui = operationPage("View Catalogue", "Customer Menu", [this] { pages->setCurrentIndex(1); });
    catalogue = new QTableWidget;
    configureTable(catalogue, {"ID", "Product", "Category", "Price", "Stock"});
    ui.body->addWidget(catalogue);
    auto* refresh = button("Refresh");
    ui.body->addWidget(refresh, 0, Qt::AlignLeft);
    connect(refresh, &QPushButton::clicked, this, [this] { refreshProducts(); });
    return ui.widget;
}

QWidget* MainWindow::makeCheckoutPage() {
    auto ui = operationPage("Create Bill", "Customer Menu", [this] { pages->setCurrentIndex(1); });
    ui.body->addWidget(new QLabel("Select a product"));
    checkoutProducts = new QTableWidget;
    configureTable(checkoutProducts, {"ID", "Product", "Category", "Price", "Stock"});
    ui.body->addWidget(checkoutProducts, 3);
    auto* add = button("Add Selected Product", true);
    ui.body->addWidget(add, 0, Qt::AlignLeft);
    ui.body->addWidget(new QLabel("Cart"));
    cartTable = new QTableWidget;
    configureTable(cartTable, {"ID", "Product", "Quantity", "Price", "Subtotal"});
    ui.body->addWidget(cartTable, 2);
    auto* actions = new QHBoxLayout;
    auto* remove = button("Remove Item");
    auto* clear = button("Clear Cart");
    cartTotal = new QLabel("Subtotal: Rs. 0.00");
    auto* pay = button("Generate Bill", true);
    actions->addWidget(remove);
    actions->addWidget(clear);
    actions->addStretch();
    actions->addWidget(cartTotal);
    actions->addWidget(pay);
    ui.body->addLayout(actions);

    connect(add, &QPushButton::clicked, this, [this] { addToCart(); });
    connect(remove, &QPushButton::clicked, this, [this] { removeFromCart(); });
    connect(clear, &QPushButton::clicked, this, [this] { cart.clearCart(); refreshCart(); });
    connect(pay, &QPushButton::clicked, this, [this] { checkout(); });
    return ui.widget;
}

void MainWindow::refreshCart() {
    const auto& items = cart.getItems();
    cartTable->setRowCount(static_cast<int>(items.size()));
    for (int i = 0; i < static_cast<int>(items.size()); ++i) {
        const CartItem& item = items[i];
        const auto& p = item.getProduct();
        cell(cartTable, i, 0, QString::number(p.getProductId()), p.getProductId());
        cell(cartTable, i, 1, q(p.getName()));
        cell(cartTable, i, 2, QString::number(item.getQuantity()));
        cell(cartTable, i, 3, money(p.getPrice()));
        cell(cartTable, i, 4, money(item.getSubtotal()));
    }
    cartTotal->setText("Subtotal: " + money(cart.getTotal()));
}

void MainWindow::addToCart() {
    const int id = selectedId(checkoutProducts);
    Product* product = shop.products.searchProduct(id);
    if (!product) {
        QMessageBox::information(this, "Choose a product", "Select a product row first.");
        return;
    }
    if (product->getStockQuantity() <= 0) {
        QMessageBox::information(this, "Out of stock", "This item is out of stock.");
        return;
    }
    bool ok = false;
    const int quantity = QInputDialog::getInt(this, "Add to Cart", q(product->getName()) + " · Quantity:",
                                             1, 1, std::min(1000000, product->getStockQuantity()), 1, &ok);
    if (!ok) return;
    try {
        cart.addToCart(*product, quantity);
        refreshCart();
    } catch (const std::exception& error) { warning(this, error); }
}

void MainWindow::removeFromCart() {
    const int id = selectedId(cartTable);
    if (id < 0) {
        QMessageBox::information(this, "Choose a cart item", "Select an item in the cart first.");
        return;
    }
    cart.removeFromCart(id);
    refreshCart();
}

void MainWindow::checkout() {
    if (cart.getItems().empty()) {
        QMessageBox::information(this, "Empty cart", "Add at least one product first.");
        return;
    }
    auto customer = askCustomer();
    if (!customer) return;
    const MembershipType tier = customer->getMembershipType() == "Premium"
        ? MembershipType::Premium : MembershipType::Regular;
    PriceSummary summary = shop.engine.calculateSummary(cart, shop.rules, tier);
    QStringList lines;
    lines << "CUSTOMER: " + q(customer->getName());
    lines << "MEMBERSHIP: " + q(customer->getMembershipType());
    lines << "----------------------------------------------";
    for (const auto& item : cart.getItems()) {
        lines << q(item.getProduct().getName()) + "  x" + QString::number(item.getQuantity())
              + "  = " + money(item.getSubtotal());
    }
    lines << "----------------------------------------------";
    lines << "SUBTOTAL: " + money(summary.subtotal);
    for (const auto& reduction : summary.breakdown)
        lines << q(reduction.name) + ":  -" + money(reduction.amount);
    lines << "TOTAL DISCOUNT: -" + money(summary.discount);
    lines << "AMOUNT PAYABLE: " + money(summary.finalAmount);

    QDialog preview(this);
    preview.setWindowTitle("Invoice · Review Before Purchase");
    preview.resize(520, 490);
    auto* outer = new QVBoxLayout(&preview);
    outer->addWidget(heading("Your Invoice"));
    auto* text = new QTextEdit;
    text->setReadOnly(true);
    text->setPlainText(lines.join('\n'));
    text->setStyleSheet("QTextEdit { background: white; font-family: Menlo, Consolas, monospace; }");
    outer->addWidget(text);
    auto* actions = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
    actions->button(QDialogButtonBox::Ok)->setText("Confirm & Save Purchase");
    outer->addWidget(actions);
    connect(actions, &QDialogButtonBox::accepted, &preview, &QDialog::accept);
    connect(actions, &QDialogButtonBox::rejected, &preview, &QDialog::reject);
    if (preview.exec() != QDialog::Accepted) return;

    // Match the terminal checkout: inventory changes only after confirmation,
    // then the transaction is saved; roll back stock on failures.
    ProductManager backup = shop.products;
    try {
        for (const auto& item : cart.getItems()) {
            Product* p = shop.products.searchProduct(item.getProduct().getProductId());
            if (!p || p->getStockQuantity() < item.getQuantity())
                throw std::runtime_error("Insufficient stock at checkout.");
            p->setStockQuantity(p->getStockQuantity() - item.getQuantity());
        }
        shop.files.saveProducts(shop.products, PRODUCT_FILE);
        shop.files.saveTransaction(*customer, cart, summary, TRANSACTION_FILE);
        cart.clearCart();
        refreshProducts();
        refreshCart();
        QMessageBox::information(this, "Purchase completed",
                                 "Bill saved and stock updated successfully.\nAmount paid: "
                                 + money(summary.finalAmount));
    } catch (const std::exception& error) {
        shop.products = backup;
        QString message = q(error.what());
        try { shop.files.saveProducts(shop.products, PRODUCT_FILE); }
        catch (const std::exception& rollback) {
            message += "\nWARNING: Could not restore saved stock: " + q(rollback.what());
        }
        QMessageBox::critical(this, "Purchase not completed", message);
    }
}
