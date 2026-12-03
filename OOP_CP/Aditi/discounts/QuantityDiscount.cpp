#include "QuantityDiscount.h"
#include <stdexcept>
QuantityDiscount::QuantityDiscount(int minimumQuantity, double discountPercentage) {
    if (minimumQuantity <= 0 || discountPercentage < 0 || discountPercentage > 100) throw std::invalid_argument("Invalid quantity discount settings.");
    this->minimumQuantity=minimumQuantity; this->discountPercentage=discountPercentage;
}
double QuantityDiscount::calculateDiscount(double unitPrice, int quantity, MembershipType membership) const {
    (void)membership;
    const double subtotal = unitPrice * quantity;
    if (quantity < minimumQuantity) return 0.0;
    return subtotal * discountPercentage / 100.0;
}
const char* QuantityDiscount::getRuleName() const { return "Bulk Discount"; }
