#include "OwnerMenu.h"
#include "Shop.h"
#include "ConsoleInput.h"
#include <iostream>
using namespace std;
using namespace ConsoleInput;

void addProduct(Shop& shop) {
    int id = askInt("New product ID: ", 1, 1000000);
    if (shop.products.productExists(id)) { cout << "Product ID already exists.\n"; return; }
    string name = askRequired("Product name: ");
    string category = askRequired("Category: ");
    double price = askPrice("Price (Rs.): ");
    int stock = askInt("Stock quantity: ", 0, 1000000);
    ProductManager backup = shop.products;
    shop.products.addProduct(Product(id, name, category, price, stock));
    try { shop.files.saveProducts(shop.products, PRODUCT_FILE); }
    catch (...) { shop.products = backup; throw; }
    cout << "Product added and saved.\n";
}

void updateStock(Shop& shop)
{
    // Find the product
    int id = askInt("Product ID to update stock: ", 1, 1000000);

    Product* product = shop.products.searchProduct(id);

    if (!product)
    {
        cout << "Product not found.\n";
        return;
    }

    int oldStock = product->getStockQuantity();

    cout << "Product: " << product->getName() << "\n";
    cout << "Current stock: " << oldStock << "\n";

    // Choose how to update stock
    cout << "1. Add received stock\n";
    cout << "2. Set exact stock quantity\n";

    int choice = askInt("Select option: ", 1, 2);
    int newStock;

    if (choice == 1)
    {
        // Add new stock to existing stock
        if (oldStock >= 1000000)
        {
            cout << "Stock is already at the allowed maximum.\n";
            return;
        }

        int received = askInt(
            "Units received: ", 1, 1000000 - oldStock
        );

        newStock = oldStock + received;
    }
    else
    {
        // Set the exact available stock
        newStock = askInt(
            "New total stock quantity: ", 0, 1000000
        );
    }

    // Save a backup before modification
    ProductManager backup = shop.products;

    // Update stock only
    product->setStockQuantity(newStock);

    try
    {
        // Save updated inventory to CSV file
        shop.files.saveProducts(shop.products, PRODUCT_FILE);
    }
    catch (...)
    {
        // Restore previous data if saving fails
        shop.products = backup;
        throw;
    }

    cout << "Stock updated: "
         << oldStock << " -> " << newStock << "\n";
}

void deleteProduct(Shop& shop) {
    int id = askInt("Product ID to delete: ", 1, 1000000);
    if (!shop.products.searchProduct(id)) { cout << "Product not found.\n"; return; }
    if (!askYesNo("Delete this product?")) { cout << "Deletion cancelled.\n"; return; }
    ProductManager backup = shop.products;
    shop.products.deleteProduct(id);
    try { shop.files.saveProducts(shop.products, PRODUCT_FILE); }
    catch (...) { shop.products = backup; throw; }
    cout << "Product deleted.\n";
}
void registerMember(Shop& shop) {
    int id = askInt("New membership number: ", 1, 1000000);
    if (shop.members.findCustomer(id)) { cout << "Membership number already exists.\n"; return; }
    string name = askRequired("Member name: ");
    string email = askRequired("Member email: ");
    CustomerManager backup = shop.members;
    shop.members.addCustomer(Customer(id, name, email, "Premium", true));
    try { shop.files.saveMembers(shop.members, MEMBER_FILE); }
    catch (...) { shop.members = backup; throw; }
    cout << "Premium membership registered.\n";
}
void changeMembershipStatus(Shop& shop) {
    int id = askInt("Membership number: ", 1, 1000000);
    Customer* member = shop.members.findCustomer(id);
    if (!member) { cout << "Membership not found.\n"; return; }
    bool next = !member->isActive();
    cout << "Change " << member->getName() << " to " << (next ? "Active" : "Inactive") << "?\n";
    if (!askYesNo("Confirm status change?")) return;
    CustomerManager backup = shop.members;
    member->setActive(next);
    try { shop.files.saveMembers(shop.members, MEMBER_FILE); }
    catch (...) { shop.members = backup; throw; }
    cout << "Membership status updated.\n";
}
void ownerMenu(Shop& shop) {
    bool authenticated = false;
    for (int tries = 0; tries < 3; ++tries) {
        if (ask("Owner PIN: ") == DEMO_OWNER_PIN) { authenticated = true; break; }
        cout << "Incorrect PIN.\n";
    }
    if (!authenticated) { cout << "Access denied. Returning to role selection.\n"; return; }
    while (true) {
        
cout << "\n------------- SHOP OWNER MENU -------------\n"
     << "1. View products\n"
     << "2. Add product\n"
     << "3. Update stock\n"
     << "4. Delete product\n"
     << "5. View members\n"
     << "6. Register member\n"
     << "7. Activate/deactivate membership\n"
     << "8. View transaction history\n"
     << "0. Back\n";

        int choice = askInt("Select option: ", 0, 8);
        if (choice == 0) return;
        try {
            switch (choice) {
                case 1: shop.products.displayProducts(); break;
                case 2: addProduct(shop); break;
                case 3: updateStock(shop); break;
                case 4: deleteProduct(shop); break;
                case 5: shop.members.displayCustomers(); break;
                case 6: registerMember(shop); break;
                case 7: changeMembershipStatus(shop); break;
                case 8: shop.files.displayTransactions(TRANSACTION_FILE); break;
            }
        } catch (const exception& ex) {
            cout << "Operation failed: " << ex.what() << "\n";
        }
    }
}
