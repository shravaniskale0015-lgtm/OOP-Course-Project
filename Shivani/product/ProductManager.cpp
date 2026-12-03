#include "ProductManager.h"
#include <iostream>
#include <iomanip>
bool ProductManager::addProduct(const Product& p) {
    if (productExists(p.getProductId())) return false;
    products.push_back(p); return true;
}
Product* ProductManager::searchProduct(int id) {
    for (auto& p : products) if (p.getProductId()==id) return &p;
    return nullptr;
}
Product* ProductManager::searchProduct(const std::string& name) {
    for (auto& p : products) if (p.getName()==name) return &p;
    return nullptr;
}
bool ProductManager::deleteProduct(int id) {
    for(auto it=products.begin();it!=products.end();++it)
        if(it->getProductId()==id){products.erase(it);return true;}
    return false;
}
bool ProductManager::productExists(int id) const {
    for(const auto& p:products) if(p.getProductId()==id) return true;
    return false;
}
int ProductManager::getProductCount() const { return static_cast<int>(products.size()); }
const std::vector<Product>& ProductManager::getProducts() const { return products; }
void ProductManager::displayProducts() const {
    std::cout << "\n======================= PRODUCT CATALOGUE =======================\n";
    std::cout << std::left << std::setw(7) << "ID" << std::setw(26) << "PRODUCT"
              << std::setw(18) << "CATEGORY" << std::right << std::setw(12)
              << "PRICE (Rs)" << std::setw(9) << "STOCK" << "\n";
    std::cout << std::string(72,'-') << "\n";
    for(const auto& p:products) p.display();
    if(products.empty()) std::cout << "No products available.\n";
    std::cout << std::string(72,'-') << "\n";
}
