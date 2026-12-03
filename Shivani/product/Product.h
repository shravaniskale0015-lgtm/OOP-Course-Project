#ifndef PRODUCT_H
#define PRODUCT_H
#include <string>
class Product {
    int productId;
    std::string name, category;
    double price;
    int stockQuantity;
public:
    Product();
    Product(int id, const std::string& name, const std::string& category, double price, int stock);
    int getProductId() const;
    std::string getName() const;
    std::string getCategory() const;
    double getPrice() const;
    int getStockQuantity() const;
    void setName(const std::string& value);
    void setCategory(const std::string& value);
    void setPrice(double value);
    void setStockQuantity(int value);
    void display() const;
};
#endif
