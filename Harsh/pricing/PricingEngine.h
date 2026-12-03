#ifndef PRICING_ENGINE_H
#define PRICING_ENGINE_H
#include "Cart.h"
#include "DiscountRule.h"
#include <string>
#include <vector>

struct RuleDiscount {
    std::string name;
    double amount = 0.0;
};
struct PriceSummary {
    double subtotal = 0.0;
    double discount = 0.0;
    double finalAmount = 0.0;
    std::vector<RuleDiscount> breakdown;
};
class PricingEngine {
public:
    double calculateSubtotal(const Cart& cart) const;
    double calculateTotalDiscount(const Cart& cart, const std::vector<DiscountRule*>& rules,
                                  MembershipType membership) const;
    double calculateFinalPrice(const Cart& cart, const std::vector<DiscountRule*>& rules,
                               MembershipType membership) const;
    PriceSummary calculateSummary(const Cart& cart, const std::vector<DiscountRule*>& rules,
                                  MembershipType membership) const;
};
#endif
