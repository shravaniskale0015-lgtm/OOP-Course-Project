#ifndef PRODUCT_MANAGER_H
#define PRODUCT_MANAGER_H
#include "Product.h"
#include <vector>
#include <string>
class ProductManager {
    std::vector<Product> products;
public:
    bool addProduct(const Product& product);
    Product* searchProduct(int id);
    Product* searchProduct(const std::string& name);
    bool deleteProduct(int id);
    bool productExists(int id) const;
    int getProductCount() const;
    const std::vector<Product>& getProducts() const;
    void displayProducts() const;
};
#endif
