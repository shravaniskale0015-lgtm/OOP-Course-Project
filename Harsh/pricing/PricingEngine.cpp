#include "PricingEngine.h"
#include <algorithm>
#include <cmath>

namespace {
double cents(double amount) { return std::round(amount * 100.0) / 100.0; }
}
double PricingEngine::calculateSubtotal(const Cart& cart) const {
    double sum = 0;
    for (const auto& item : cart.getItems()) sum += cents(item.getSubtotal());
    return cents(sum);
}
PriceSummary PricingEngine::calculateSummary(const Cart& cart,
                                              const std::vector<DiscountRule*>& rules,
                                              MembershipType membership) const {
    PriceSummary summary;
    summary.subtotal = calculateSubtotal(cart);
    for (const auto* rule : rules) {
        if (rule) summary.breakdown.push_back({rule->getRuleName(), 0});
    }
    for (const auto& item : cart.getItems()) {
        double remaining = cents(item.getSubtotal());
        std::size_t index = 0;
        for (const auto* rule : rules) {
            if (!rule) continue;
            const double proposed = cents(std::max(0.0,
                rule->calculateDiscount(item.getProduct().getPrice(), item.getQuantity(), membership)));
            const double applied = std::min(remaining, proposed);
            summary.breakdown[index++].amount += applied;
            remaining = cents(remaining - applied);
        }
    }
    for (auto& row : summary.breakdown) {
        row.amount = cents(row.amount);
        summary.discount += row.amount;
    }
    summary.discount = cents(std::min(summary.subtotal, summary.discount));
    summary.finalAmount = cents(std::max(0.0, summary.subtotal - summary.discount));
    return summary;
}
double PricingEngine::calculateTotalDiscount(const Cart& cart,
                                              const std::vector<DiscountRule*>& rules,
                                              MembershipType membership) const {
    return calculateSummary(cart, rules, membership).discount;
}
double PricingEngine::calculateFinalPrice(const Cart& cart,
                                           const std::vector<DiscountRule*>& rules,
                                           MembershipType membership) const {
    return calculateSummary(cart, rules, membership).finalAmount;
}
