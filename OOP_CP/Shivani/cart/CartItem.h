#ifndef CART_ITEM_H
#define CART_ITEM_H
#include "Product.h"
class CartItem {
    Product product;
    int quantity;
public:
    CartItem(const Product& product, int quantity);
    const Product& getProduct() const;
    int getQuantity() const;
    double getSubtotal() const;
    void display() const;
};
#endif
