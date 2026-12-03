#ifndef SHOP_H
#define SHOP_H
#include "Product.h"
#include "ProductManager.h"
#include "Customer.h"
#include "CustomerManager.h"
#include "Cart.h"
#include "PercentageDiscount.h"
#include "QuantityDiscount.h"
#include "MembershipDiscount.h"
#include "DiscountPolicy.h"
#include "PricingEngine.h"
#include "FileManager.h"
#include <filesystem>
#include <string>
#include <vector>

// Paths relative to the OOP_CP project root (used by both launch scripts).
inline const std::string PRODUCT_FILE = "Shravani/data/products.csv";
inline const std::string MEMBER_FILE = "Shravani/data/members.csv";
inline const std::string TRANSACTION_FILE = "Shravani/data/transactions.csv";
inline const std::string POLICY_FILE = "Aditi/assets/discount_policy.txt";
inline const std::string DEMO_OWNER_PIN = "2468"; // Demo only; not secure authentication.

struct Shop {
    ProductManager products;
    CustomerManager members;
    FileManager files;
    PricingEngine engine;
    DiscountPolicy policy;
    PercentageDiscount general;
    QuantityDiscount bulk;
    MembershipDiscount premium;
    std::vector<DiscountRule*> rules;

    explicit Shop(const DiscountPolicy& settings)
        : policy(settings), general(settings.generalPercent),
          bulk(settings.bulkMinimumQuantity, settings.bulkPercent),
          premium(settings.premiumPercent), rules{&general, &bulk, &premium} {}

    void initialize() {
        std::filesystem::create_directories("Shravani/data");
        if (std::filesystem::exists(PRODUCT_FILE)) {
            files.loadProducts(products, PRODUCT_FILE);
        } else {
            // Demonstration catalogue is created only on the first launch.
            products.addProduct(Product(101, "Gaming Laptop", "Electronics", 85000, 8));
            products.addProduct(Product(102, "Wireless Mouse", "Accessories", 800, 30));
            products.addProduct(Product(103, "Mechanical Keyboard", "Accessories", 2400, 15));
            products.addProduct(Product(104, "USB-C Hub", "Accessories", 1600, 20));
            files.saveProducts(products, PRODUCT_FILE);
        }
        if (std::filesystem::exists(MEMBER_FILE)) {
            files.loadMembers(members, MEMBER_FILE);
        } else {
            // Start with an empty register. New members are added through the owner menu.
            // Existing member records are always loaded from members.csv.
            files.saveMembers(members, MEMBER_FILE);
        }
    }
};

#endif
