#include "Shop.h"
#include "ConsoleInput.h"
#include "Checkout.h"
#include "OwnerMenu.h"
#include <iostream>
using namespace std;
using namespace ConsoleInput;

int main() {
    try {
        Shop shop(DiscountPolicy::load(POLICY_FILE));
        shop.initialize();
        cout << "\n================================================\n"
             << "     DYNAMIC PRICING & DISCOUNT RULE ENGINE\n"
             << "================================================\n";
        while (true) {
            cout << "\n----------- SELECT ROLE -----------\n"
                 << "1. Customer\n2. Shop owner\n0. Exit\n";
            int role = askInt("Select option: ", 0, 2);
            if (role == 0) { cout << "Goodbye!\n"; return 0; }
            if (role == 1) customerMenu(shop);
            else ownerMenu(shop);
        }
    } catch (const exception& ex) {
        cerr << "Application error: " << ex.what() << "\n";
        return 1;
    }
}

