#include "CustomerManager.h"
#include <iostream>

bool CustomerManager::addCustomer(const Customer& customer) {
    if (customer.getCustomerId() <= 0 || findCustomer(customer.getCustomerId())) return false;
    customers.push_back(customer);
    return true;
}
Customer* CustomerManager::findCustomer(int id) {
    for (auto& member : customers)
        if (member.getCustomerId() == id) return &member;
    return nullptr;
}
const Customer* CustomerManager::findCustomer(int id) const {
    for (const auto& member : customers)
        if (member.getCustomerId() == id) return &member;
    return nullptr;
}
bool CustomerManager::removeCustomer(int id) {
    for (auto it = customers.begin(); it != customers.end(); ++it) {
        if (it->getCustomerId() == id) { customers.erase(it); return true; }
    }
    return false;
}
const std::vector<Customer>& CustomerManager::getCustomers() const { return customers; }
void CustomerManager::displayCustomers() const {
    std::cout << "\n---------------- REGISTERED MEMBERS ----------------\n";
    if (customers.empty()) std::cout << "No registered members.\n";
    for (const auto& member : customers) member.display();
}
