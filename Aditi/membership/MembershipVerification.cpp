#include "MembershipVerification.h"
#include "Shop.h"
#include "ConsoleInput.h"
#include <iostream>
using namespace std;
using namespace ConsoleInput;

Customer selectCustomer(const Shop& shop) {
    if (!askYesNo("Are you a registered premium member?")) {
        string name = ask("Your name (Enter to skip): ");
        if (name.empty()) name = "Walk-in Customer";
        return Customer(0, name, "", "Regular");
    }
    while (true) {
        int number = askInt("Membership number: ", 1, 1000000);
        const Customer* member = shop.members.findCustomer(number);
        if (member && member->isActive()) {
            cout << "Verified: " << member->getName() << " — Premium discount eligible.\n";
            return *member;
        }
        cout << "Membership not found or inactive. No premium discount applied.\n";
        if (!askYesNo("Try another membership number?")) {
            string name = ask("Your name (Enter to skip): ");
            if (name.empty()) name = "Walk-in Customer";
            return Customer(0, name, "", "Regular");
        }
    }
}
