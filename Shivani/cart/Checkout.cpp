#include "Checkout.h"
#include "Shop.h"
#include "ConsoleInput.h"
#include "MembershipVerification.h"
#include <iostream>
#include <iomanip>
using namespace std;
using namespace ConsoleInput;

void invoice(const Customer& customer, const Cart& cart, const PriceSummary& summary) {
    cout << "\n======================== INVOICE ========================\n";
    cout << "Customer: " << customer.getName() << " | Type: " << customer.getMembershipType();
    if (customer.getCustomerId() > 0) cout << " | Member #: " << customer.getCustomerId();
    cout << "\n---------------------------------------------------------\n";
    cout << left << setw(25) << "ITEM" << right << setw(6) << "QTY"
         << setw(12) << "PRICE" << setw(13) << "TOTAL" << "\n";
    cout << fixed << setprecision(2);
    for (const auto& item : cart.getItems()) {
        cout << left << setw(25) << item.getProduct().getName()
             << right << setw(6) << item.getQuantity()
             << setw(12) << item.getProduct().getPrice()
             << setw(13) << item.getSubtotal() << "\n";
    }
    cout << "---------------------------------------------------------\n";
    cout << "Subtotal: Rs. " << summary.subtotal << "\n";
    for (const auto& reduction : summary.breakdown)
        cout << reduction.name << ": -Rs. " << reduction.amount << "\n";
    cout << "Total Discount: -Rs. " << summary.discount << "\n";
    cout << "AMOUNT PAYABLE: Rs. " << summary.finalAmount << "\n";
    cout << "=========================================================\n";
}

void createBill(Shop& shop) {
    shop.products.displayProducts();
    Cart cart;
    cout << "\nEnter product IDs to add items. Enter 0 to finish.\n";
    while (true) {
        int id = askInt("Product ID (0 to finish): ", 0, 1000000);
        if (id == 0) break;
        Product* product = shop.products.searchProduct(id);
        if (!product) { cout << "Product not found.\n"; continue; }
        cout << product->getName() << " | Available stock: " << product->getStockQuantity() << "\n";
        int quantity = askInt("Quantity: ", 1, 1000000);
        try {
            cart.addToCart(*product, quantity);
            cout << "Item added to cart.\n";
        } catch (const exception& ex) {
            cout << "Cannot add item: " << ex.what() << "\n";
        }
    }
    if (cart.getItems().empty()) {
        cout << "Cart is empty. No bill generated.\n";
        return;
    }
    cart.displayCart();
    Customer customer = selectCustomer(shop);
    MembershipType tier = customer.getMembershipType() == "Premium"
                        ? MembershipType::Premium : MembershipType::Regular;
    PriceSummary summary = shop.engine.calculateSummary(cart, shop.rules, tier);
    invoice(customer, cart, summary);
    if (!askYesNo("Confirm purchase and save transaction?")) {
        cout << "Purchase cancelled. Stock and history are unchanged.\n";
        return;
    }
    // Keep a backup to restore stock if saving fails.
    ProductManager backup = shop.products;
    try {
        for (const auto& item : cart.getItems()) {
            Product* product = shop.products.searchProduct(item.getProduct().getProductId());
            if (!product || product->getStockQuantity() < item.getQuantity())
                throw runtime_error("Insufficient stock at checkout.");
            product->setStockQuantity(product->getStockQuantity() - item.getQuantity());
        }
        shop.files.saveProducts(shop.products, PRODUCT_FILE);
        shop.files.saveTransaction(customer, cart, summary, TRANSACTION_FILE);
        cout << "Purchase completed. Stock updated and transaction saved.\n";
    } catch (const exception& ex) {
        shop.products = backup;
        try { shop.files.saveProducts(shop.products, PRODUCT_FILE); }
        catch (const exception& rollback) {
            cerr << "WARNING: Could not restore saved stock: " << rollback.what() << "\n";
        }
        cout << "Purchase not completed: " << ex.what() << "\n";
    }
}

void customerMenu(Shop& shop) {
    while (true) {
        cout << "\n----------- CUSTOMER MENU -----------\n"
             << "1. View catalogue\n2. Create bill\n0. Back\n";
        int choice = askInt("Select option: ", 0, 2);
        if (choice == 0) return;
        if (choice == 1) shop.products.displayProducts();
        else createBill(shop);
    }
}
