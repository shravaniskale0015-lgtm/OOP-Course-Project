#ifndef CUSTOMER_H
#define CUSTOMER_H
#include <string>
class Customer {
    int customerId;
    std::string name, email, membershipType;
    bool active;
public:
    Customer(int id, const std::string& name, const std::string& email,
             const std::string& membership, bool active = true);
    int getCustomerId() const;
    std::string getName() const;
    std::string getEmail() const;
    std::string getMembershipType() const;
    bool isActive() const;
    void setActive(bool value);
    void display() const;
};
#endif
