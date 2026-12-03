#ifndef DISCOUNT_POLICY_H
#define DISCOUNT_POLICY_H
#include <string>

struct DiscountPolicy {
    double generalPercent = 0;
    int bulkMinimumQuantity = 0;
    double bulkPercent = 0;
    double premiumPercent = 0;

    static DiscountPolicy load(const std::string& path);
};
#endif
