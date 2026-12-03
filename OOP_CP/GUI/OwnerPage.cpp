#include "MainWindow.h"
#include "GuiHelpers.h"

using namespace guihelpers;

QWidget* MainWindow::makeInventoryPage() {
    auto ui = operationPage("Products", "Shop Owner Menu", [this] { pages->setCurrentIndex(2); });
    // The heading changes according to the selected menu item.
    inventoryHeading = ui.widget->findChild<QLabel*>("heading");
    ownerProducts = new QTableWidget;
    configureTable(ownerProducts, {"ID", "Product", "Category", "Price", "Stock"});
    ui.body->addWidget(ownerProducts);
    inventoryAction = button("Update Stock", true);
    ui.body->addWidget(inventoryAction, 0, Qt::AlignLeft);
    connect(inventoryAction, &QPushButton::clicked, this, [this] {
        if (inventoryMode == 1) updateStock();
        else if (inventoryMode == 2) deleteProduct();
    });
    return ui.widget;
}
void MainWindow::refreshTransactions() {
    QFile file(q(TRANSACTION_FILE));
    if (!file.exists()) {
        ownerTransactions->setRowCount(0);
        return;
    }
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QMessageBox::warning(this, "Transactions", "Cannot open transaction history file.");
        return;
    }
    QTextStream input(&file);
    const QString header = "timestamp,member_id,customer_name,membership,item_count,subtotal,discount_breakdown,total_discount,payable,items";
    const QString first = input.readLine().trimmed();
    if (first != header) {
        QMessageBox::warning(this, "Transactions", "The transaction history header is invalid.");
        return;
    }
    ownerTransactions->setRowCount(0);
    while (!input.atEnd()) {
        const QString line = input.readLine();
        if (line.trimmed().isEmpty()) continue;
        const QStringList row = line.split(',');
        if (row.size() != 10) {
            QMessageBox::warning(this, "Transactions", "A transaction record has an invalid format.");
            ownerTransactions->setRowCount(0);
            return;
        }
        int r = ownerTransactions->rowCount();
        ownerTransactions->insertRow(r);
        for (int i = 0; i < 7; ++i) {
            const int from[] = {0, 2, 3, 5, 7, 8, 9};
            cell(ownerTransactions, r, i, row[from[i]]);
        }
    }
}

void MainWindow::addProduct() {
    QDialog dialog(this);
    dialog.setWindowTitle("Add Product");
    auto* outer = new QVBoxLayout(&dialog);
    auto* form = new QFormLayout;
    auto* id = new QSpinBox;
    id->setRange(1, 1000000);
    auto* name = new QLineEdit;
    auto* category = new QLineEdit;
    auto* price = new QDoubleSpinBox;
    price->setRange(0, 1000000000);
    price->setDecimals(2);
    price->setPrefix("Rs. ");
    auto* stock = new QSpinBox;
    stock->setRange(0, 1000000);
    form->addRow("New product ID:", id);
    form->addRow("Product name:", name);
    form->addRow("Category:", category);
    form->addRow("Price:", price);
    form->addRow("Stock:", stock);
    outer->addLayout(form);
    auto* actions = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
    outer->addWidget(actions);
    connect(actions, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(actions, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
    if (dialog.exec() != QDialog::Accepted) return;
    try {
        if (shop.products.productExists(id->value()))
            throw std::invalid_argument("Product ID already exists.");
        Product newProduct(id->value(), name->text().trimmed().toStdString(),
                           category->text().trimmed().toStdString(), price->value(), stock->value());
        ProductManager backup = shop.products;
        shop.products.addProduct(newProduct);
        try { shop.files.saveProducts(shop.products, PRODUCT_FILE); }
        catch (...) { shop.products = backup; throw; }
        refreshProducts();
        QMessageBox::information(this, "Added", "Product successfully added.");
    } catch (const std::exception& error) { warning(this, error); }
}

void MainWindow::updateStock() {
    Product* product = shop.products.searchProduct(selectedId(ownerProducts));
    if (!product) {
        QMessageBox::information(this, "Choose a product", "Select a product row first.");
        return;
    }
    bool ok = false;
    const QString mode = QInputDialog::getItem(this, "Update Stock", q(product->getName())
        + " | Current stock: " + QString::number(product->getStockQuantity()),
        {"Add received stock", "Set exact stock quantity"}, 0, false, &ok);
    if (!ok) return;
    int newStock = product->getStockQuantity();
    if (mode == "Add received stock") {
        if (newStock >= 1000000) {
            QMessageBox::information(this, "Stock limit", "Stock is already at the allowed maximum.");
            return;
        }
        const int received = QInputDialog::getInt(this, "Stock Delivery", "Units received:",
                                                  1, 1, 1000000 - newStock, 1, &ok);
        if (!ok) return;
        newStock += received;
    } else {
        newStock = QInputDialog::getInt(this, "Stock Count", "Actual total stock:",
                                       newStock, 0, 1000000, 1, &ok);
        if (!ok) return;
    }
    ProductManager backup = shop.products;
    try {
        product->setStockQuantity(newStock);
        shop.files.saveProducts(shop.products, PRODUCT_FILE);
        refreshProducts();
        QMessageBox::information(this, "Updated", "Stock quantity successfully saved.");
    } catch (const std::exception& error) {
        shop.products = backup;
        warning(this, error);
    }
}

void MainWindow::deleteProduct() {
    const int id = selectedId(ownerProducts);
    Product* product = shop.products.searchProduct(id);
    if (!product) {
        QMessageBox::information(this, "Choose a product", "Select a product row first.");
        return;
    }
    if (QMessageBox::question(this, "Delete Product", "Delete " + q(product->getName())
                              + " (ID " + QString::number(id) + ") permanently?") != QMessageBox::Yes) return;
    ProductManager backup = shop.products;
    try {
        shop.products.deleteProduct(id);
        shop.files.saveProducts(shop.products, PRODUCT_FILE);
        refreshProducts();
    } catch (const std::exception& error) {
        shop.products = backup;
        warning(this, error);
    }
}
