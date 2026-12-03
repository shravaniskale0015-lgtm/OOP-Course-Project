#include "CartItem.h"
#include <stdexcept>
#include <iostream>
#include <iomanip>
CartItem::CartItem(const Product& p,int q):product(p),quantity(q){
    if(q<=0)throw std::invalid_argument("Cart quantity must be positive.");
    if(q>p.getStockQuantity())throw std::invalid_argument("Requested quantity exceeds stock.");
}
const Product& CartItem::getProduct()const{return product;}
int CartItem::getQuantity()const{return quantity;}
double CartItem::getSubtotal()const{return product.getPrice()*quantity;}
void CartItem::display()const{
    std::cout<<product.getName()<<" x "<<quantity<<" = Rs. "<<std::fixed<<std::setprecision(2)<<getSubtotal()<<"\n";
}
