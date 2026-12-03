#ifndef FILE_MANAGER_H
#define FILE_MANAGER_H
#include "ProductManager.h"
#include "CustomerManager.h"
#include "Customer.h"
#include "Cart.h"
#include "PricingEngine.h"
#include <string>

class FileManager {
public:
    // Loading an existing corrupt file throws. The application never overwrites it with demo data.
    void loadProducts(ProductManager& manager, const std::string& path) const;
    void saveProducts(const ProductManager& manager, const std::string& path) const;
    void loadMembers(CustomerManager& manager, const std::string& path) const;
    void saveMembers(const CustomerManager& manager, const std::string& path) const;
    void saveTransaction(const Customer& customer, const Cart& cart,
                         const PriceSummary& summary, const std::string& path) const;
    void displayTransactions(const std::string& path) const;
};
#endif
