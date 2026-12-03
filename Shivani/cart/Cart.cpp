#include "Cart.h"
#include <iostream>
#include <stdexcept>

void Cart::addToCart(const Product& product, int quantity) {
    if (quantity <= 0) throw std::invalid_argument("Quantity must be positive.");
    if (quantity > product.getStockQuantity())
        throw std::invalid_argument("Requested quantity exceeds available stock.");
    for (auto& item : items) {
        if (item.getProduct().getProductId() == product.getProductId()) {
            if (quantity > product.getStockQuantity() - item.getQuantity())
                throw std::invalid_argument("Total cart quantity exceeds available stock.");
            item = CartItem(product, item.getQuantity() + quantity);
            return;
        }
    }
    items.emplace_back(product, quantity);
}
bool Cart::removeFromCart(int id) {
    for (auto it = items.begin(); it != items.end(); ++it) {
        if (it->getProduct().getProductId() == id) {
            items.erase(it);
            return true;
        }
    }
    return false;
}
void Cart::clearCart() { items.clear(); }
double Cart::getTotal() const {
    double total = 0;
    for (const auto& item : items) total += item.getSubtotal();
    return total;
}
const std::vector<CartItem>& Cart::getItems() const { return items; }
void Cart::displayCart() const {
    std::cout << "\n---------------- SHOPPING CART ----------------\n";
    if (items.empty()) { std::cout << "Cart is empty.\n"; return; }
    for (const auto& item : items) item.display();
    std::cout << "Subtotal: Rs. " << getTotal() << "\n";
}
