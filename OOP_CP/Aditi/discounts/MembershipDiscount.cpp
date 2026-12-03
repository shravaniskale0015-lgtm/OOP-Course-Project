#include "MembershipDiscount.h"
#include <stdexcept>
MembershipDiscount::MembershipDiscount(double premiumDiscountPercentage) {
    if (premiumDiscountPercentage < 0 || premiumDiscountPercentage > 100) throw std::invalid_argument("Membership discount must be 0..100.");
    this->premiumDiscountPercentage=premiumDiscountPercentage;
}
double MembershipDiscount::calculateDiscount(double unitPrice, int quantity, MembershipType membership) const {
    const double subtotal = unitPrice * quantity;
    if (membership != MembershipType::Premium) return 0.0;
    return subtotal * premiumDiscountPercentage / 100.0;
}
const char* MembershipDiscount::getRuleName() const { return "Membership Discount"; }
