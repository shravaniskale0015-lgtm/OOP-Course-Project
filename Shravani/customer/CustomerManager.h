#ifndef CUSTOMER_MANAGER_H
#define CUSTOMER_MANAGER_H
#include "Customer.h"
#include <vector>
class CustomerManager {
    std::vector<Customer> customers;
public:
    bool addCustomer(const Customer& customer);
    Customer* findCustomer(int id);
    const Customer* findCustomer(int id) const;
    bool removeCustomer(int id);
    const std::vector<Customer>& getCustomers() const;
    void displayCustomers() const;
};
#endif
