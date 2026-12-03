#ifndef QUANTITYDISCOUNT_H
#define QUANTITYDISCOUNT_H
#include "DiscountRule.h"
class QuantityDiscount : public DiscountRule {
    int minimumQuantity; double discountPercentage;
public:
    QuantityDiscount(int minimumQuantity, double discountPercentage);
    double calculateDiscount(double unitPrice, int quantity, MembershipType membership) const override;
    const char* getRuleName() const override;
};
#endif
