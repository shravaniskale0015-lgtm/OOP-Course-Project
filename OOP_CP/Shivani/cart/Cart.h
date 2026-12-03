#ifndef CART_H
#define CART_H
#include "CartItem.h"
#include <vector>
class Cart {
    std::vector<CartItem> items;
public:
    void addToCart(const Product& product,int quantity);
    bool removeFromCart(int productId);
    void clearCart();
    double getTotal()const;
    const std::vector<CartItem>& getItems()const;
    void displayCart()const;
};
#endif
