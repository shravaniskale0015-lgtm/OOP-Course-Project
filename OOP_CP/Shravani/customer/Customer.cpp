#include "Customer.h"
#include <iostream>
#include <stdexcept>

namespace {
bool safeText(const std::string& value) {
    return !value.empty() && value.find_first_of(",\r\n") == std::string::npos;
}
}
Customer::Customer(int id, const std::string& n, const std::string& e,
                   const std::string& membership, bool enabled)
    : customerId(id), name(n), email(e), membershipType(membership), active(enabled) {
    if (id < 0 || !safeText(n) || (membership != "Regular" && membership != "Premium") ||
        (id == 0 && (membership != "Regular" || !e.empty())) ||
        (id > 0 && (!safeText(e) || membership != "Premium")))
        throw std::invalid_argument("Invalid customer information.");
}
int Customer::getCustomerId() const { return customerId; }
std::string Customer::getName() const { return name; }
std::string Customer::getEmail() const { return email; }
std::string Customer::getMembershipType() const { return membershipType; }
bool Customer::isActive() const { return active; }
void Customer::setActive(bool value) { active = value; }
void Customer::display() const {
    std::cout << "Membership #: " << customerId << " | Name: " << name
              << " | Email: " << email << " | Status: "
              << (active ? "Active" : "Inactive") << "\n";
}
