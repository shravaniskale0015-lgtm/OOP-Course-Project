#ifndef PERCENTAGEDISCOUNT_H
#define PERCENTAGEDISCOUNT_H
#include "DiscountRule.h"
class PercentageDiscount : public DiscountRule {
    double percentage;
public:
    PercentageDiscount(double percentage);
    double calculateDiscount(double unitPrice, int quantity, MembershipType membership) const override;
    const char* getRuleName() const override;
};
#endif
