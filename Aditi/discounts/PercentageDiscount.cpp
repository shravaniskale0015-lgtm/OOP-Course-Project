#include "PercentageDiscount.h"
#include <stdexcept>
PercentageDiscount::PercentageDiscount(double percentage) {
    if (percentage < 0 || percentage > 100) throw std::invalid_argument("Percentage must be 0..100.");
    this->percentage=percentage;
}
double PercentageDiscount::calculateDiscount(double unitPrice, int quantity, MembershipType membership) const {
    (void)membership;
    const double subtotal = unitPrice * quantity;
    return subtotal * percentage / 100.0;
}
const char* PercentageDiscount::getRuleName() const { return "General Discount"; }
