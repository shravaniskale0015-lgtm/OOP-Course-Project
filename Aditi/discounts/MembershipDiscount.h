#ifndef MEMBERSHIPDISCOUNT_H
#define MEMBERSHIPDISCOUNT_H
#include "DiscountRule.h"
class MembershipDiscount : public DiscountRule {
    double premiumDiscountPercentage;
public:
    MembershipDiscount(double premiumDiscountPercentage);
    double calculateDiscount(double unitPrice, int quantity, MembershipType membership) const override;
    const char* getRuleName() const override;
};
#endif
