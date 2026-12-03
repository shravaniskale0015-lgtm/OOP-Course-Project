#include "DiscountPolicy.h"
#include <cmath>
#include <fstream>
#include <map>
#include <stdexcept>
#include <string>

namespace {
std::string trim(const std::string& input) {
    const auto first = input.find_first_not_of(" \t\r\n");
    if (first == std::string::npos) return "";
    const auto last = input.find_last_not_of(" \t\r\n");
    return input.substr(first, last - first + 1);
}
double rate(const std::map<std::string, std::string>& settings, const std::string& key) {
    auto it = settings.find(key);
    if (it == settings.end()) throw std::runtime_error("Discount policy missing " + key);
    std::size_t end = 0;
    double result = std::stod(it->second, &end);
    if (end != it->second.size() || !std::isfinite(result) || result < 0 || result > 100)
        throw std::runtime_error("Invalid discount policy value for " + key);
    return result;
}
}
DiscountPolicy DiscountPolicy::load(const std::string& path) {
    std::ifstream file(path);
    if (!file) throw std::runtime_error("Cannot open discount policy: " + path);
    std::map<std::string, std::string> settings;
    std::string line;
    int lineNumber = 0;
    while (std::getline(file, line)) {
        ++lineNumber;
        line = trim(line);
        if (line.empty() || line[0] == '#') continue;
        auto separator = line.find('=');
        if (separator == std::string::npos)
            throw std::runtime_error("Invalid discount policy line " + std::to_string(lineNumber));
        auto key = trim(line.substr(0, separator));
        auto value = trim(line.substr(separator + 1));
        if (key.empty() || value.empty() || !settings.emplace(key, value).second)
            throw std::runtime_error("Duplicate or empty discount policy field on line " + std::to_string(lineNumber));
    }
    for (const auto& pair : settings) {
        if (pair.first != "GENERAL" && pair.first != "BULK_MINIMUM_QUANTITY" &&
            pair.first != "BULK" && pair.first != "PREMIUM")
            throw std::runtime_error("Unknown discount policy field: " + pair.first);
    }
    DiscountPolicy policy;
    policy.generalPercent = rate(settings, "GENERAL");
    policy.bulkPercent = rate(settings, "BULK");
    policy.premiumPercent = rate(settings, "PREMIUM");
    auto it = settings.find("BULK_MINIMUM_QUANTITY");
    if (it == settings.end()) throw std::runtime_error("Discount policy missing BULK_MINIMUM_QUANTITY");
    std::size_t end = 0;
    int minimum = std::stoi(it->second, &end);
    if (end != it->second.size() || minimum < 1)
        throw std::runtime_error("Invalid bulk minimum quantity");
    policy.bulkMinimumQuantity = minimum;
    return policy;
}
