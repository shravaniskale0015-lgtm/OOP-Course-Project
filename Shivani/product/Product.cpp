#include "Product.h"
#include <iostream>
#include <iomanip>
#include <stdexcept>
#include <cmath>
namespace {
bool validText(const std::string& v) {
    return !v.empty() && v.find_first_of(",\r\n") == std::string::npos;
}
}
Product::Product() : productId(0), price(0), stockQuantity(0) {}
Product::Product(int id, const std::string& n, const std::string& c, double p, int stock)
    : productId(id), name(n), category(c), price(p), stockQuantity(stock) {
    if (id <= 0 || !validText(n) || !validText(c) || !std::isfinite(p) || p < 0 || stock < 0)
        throw std::invalid_argument("Invalid product details.");
}
int Product::getProductId() const { return productId; }
std::string Product::getName() const { return name; }
std::string Product::getCategory() const { return category; }
double Product::getPrice() const { return price; }
int Product::getStockQuantity() const { return stockQuantity; }
void Product::setName(const std::string& v) { if(!validText(v)) throw std::invalid_argument("Name cannot be empty or contain commas/newlines."); name=v; }
void Product::setCategory(const std::string& v) { if(!validText(v)) throw std::invalid_argument("Category cannot be empty or contain commas/newlines."); category=v; }
void Product::setPrice(double v) { if(!std::isfinite(v) || v<0) throw std::invalid_argument("Price must be finite and non-negative."); price=v; }
void Product::setStockQuantity(int v) { if(v<0) throw std::invalid_argument("Stock cannot be negative."); stockQuantity=v; }
void Product::display() const {
    std::cout << std::left << std::setw(7) << productId << std::setw(26) << name
              << std::setw(18) << category << std::right << std::setw(12)
              << std::fixed << std::setprecision(2) << price << std::setw(9) << stockQuantity << "\n";
}
