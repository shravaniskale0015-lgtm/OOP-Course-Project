#include "FileManager.h"
#include <chrono>
#include <cmath>
#include <ctime>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <vector>

namespace {
namespace fs = std::filesystem;
const std::string productHeader = "id,name,category,price,stock";
const std::string memberHeader = "membership_id,name,email,status";
const std::string transactionHeader =
    "timestamp,member_id,customer_name,membership,item_count,subtotal,discount_breakdown,total_discount,payable,items";

std::string trim(const std::string& value) {
    auto start = value.find_first_not_of(" \t\r\n");
    if (start == std::string::npos) return "";
    auto end = value.find_last_not_of(" \t\r\n");
    return value.substr(start, end - start + 1);
}
std::vector<std::string> columns(const std::string& line, std::size_t count, int number) {
    std::istringstream input(line);
    std::vector<std::string> parts;
    std::string token;
    while (std::getline(input, token, ',')) parts.push_back(trim(token));
    if (parts.size() != count)
        throw std::runtime_error("Malformed CSV on line " + std::to_string(number));
    return parts;
}
int integer(const std::string& text, int line) {
    std::size_t end = 0;
    int value = std::stoi(text, &end);
    if (end != text.size())
        throw std::runtime_error("Invalid integer on CSV line " + std::to_string(line));
    return value;
}
double decimal(const std::string& text, int line) {
    std::size_t end = 0;
    double value = std::stod(text, &end);
    if (end != text.size() || !std::isfinite(value))
        throw std::runtime_error("Invalid price on CSV line " + std::to_string(line));
    return value;
}
void replaceSafely(const std::string& path, const std::string& contents) {
    auto temporary = path + ".tmp";
    {
        std::ofstream output(temporary, std::ios::trunc | std::ios::binary);
        if (!output) throw std::runtime_error("Cannot write temporary file for " + path);
        output << contents;
        output.flush();
        if (!output) throw std::runtime_error("Error writing file: " + path);
    }
    std::error_code error;
    fs::rename(temporary, path, error);
    if (error) {
        fs::remove(temporary);
        throw std::runtime_error("Cannot replace file " + path + ": " + error.message());
    }
}
std::string timestamp() {
    auto now = std::chrono::system_clock::to_time_t(std::chrono::system_clock::now());
    auto local = std::localtime(&now);
    std::ostringstream text;
    text << std::put_time(local, "%Y-%m-%d %H:%M:%S");
    return text.str();
}
}

void FileManager::loadProducts(ProductManager& manager, const std::string& path) const {
    std::ifstream file(path);
    if (!file) throw std::runtime_error("Cannot open product catalogue: " + path);
    ProductManager staged;
    std::string line;
    int number = 0;
    while (std::getline(file, line)) {
        ++number;
        if (trim(line).empty() || (number == 1 && trim(line) == productHeader)) continue;
        try {
            auto row = columns(line, 5, number);
            Product product(integer(row[0], number), row[1], row[2],
                            decimal(row[3], number), integer(row[4], number));
            if (!staged.addProduct(product))
                throw std::runtime_error("Duplicate product ID");
        } catch (const std::exception& ex) {
            throw std::runtime_error("Invalid catalogue line " + std::to_string(number) + ": " + ex.what());
        }
    }
    if (file.bad()) throw std::runtime_error("Error reading product catalogue");
    manager = staged;
}
void FileManager::saveProducts(const ProductManager& manager, const std::string& path) const {
    std::ostringstream output;
    output << productHeader << "\n" << std::fixed << std::setprecision(2);
    for (const auto& product : manager.getProducts()) {
        output << product.getProductId() << "," << product.getName() << ","
               << product.getCategory() << "," << product.getPrice() << ","
               << product.getStockQuantity() << "\n";
    }
    replaceSafely(path, output.str());
}
void FileManager::loadMembers(CustomerManager& manager, const std::string& path) const {
    std::ifstream file(path);
    if (!file) throw std::runtime_error("Cannot open membership register: " + path);
    CustomerManager staged;
    std::string line;
    int number = 0;
    while (std::getline(file, line)) {
        ++number;
        if (trim(line).empty() || (number == 1 && trim(line) == memberHeader)) continue;
        try {
            auto row = columns(line, 4, number);
            if (row[3] != "Active" && row[3] != "Inactive")
                throw std::runtime_error("Status must be Active or Inactive");
            Customer member(integer(row[0], number), row[1], row[2], "Premium", row[3] == "Active");
            if (!staged.addCustomer(member))
                throw std::runtime_error("Duplicate or invalid membership number");
        } catch (const std::exception& ex) {
            throw std::runtime_error("Invalid member line " + std::to_string(number) + ": " + ex.what());
        }
    }
    if (file.bad()) throw std::runtime_error("Error reading membership register");
    manager = staged;
}
void FileManager::saveMembers(const CustomerManager& manager, const std::string& path) const {
    std::ostringstream output;
    output << memberHeader << "\n";
    for (const auto& member : manager.getCustomers()) {
        output << member.getCustomerId() << "," << member.getName() << ","
               << member.getEmail() << "," << (member.isActive() ? "Active" : "Inactive") << "\n";
    }
    replaceSafely(path, output.str());
}
void FileManager::saveTransaction(const Customer& customer, const Cart& cart,
                                  const PriceSummary& summary, const std::string& path) const {
    std::string previous;
    if (std::filesystem::exists(path)) {
        std::ifstream existing(path, std::ios::binary);
        if (!existing) throw std::runtime_error("Cannot read transaction history: " + path);
        std::ostringstream previousContents;
        previousContents << existing.rdbuf();
        if (existing.bad()) throw std::runtime_error("Error reading transaction history");
        previous = previousContents.str();
        if (!previous.empty() && previous.substr(0, transactionHeader.size()) != transactionHeader)
            throw std::runtime_error("Unexpected transaction history format; original file preserved");
        if (!previous.empty() && previous.back() != '\n') previous += "\n";
    }
    if (previous.empty()) previous = transactionHeader + "\n";
    std::ostringstream breakdown, items;
    breakdown << std::fixed << std::setprecision(2);
    items << std::fixed << std::setprecision(2);
    for (std::size_t i = 0; i < summary.breakdown.size(); ++i) {
        if (i) breakdown << "; ";
        breakdown << summary.breakdown[i].name << ": " << summary.breakdown[i].amount;
    }
    for (std::size_t i = 0; i < cart.getItems().size(); ++i) {
        if (i) items << "; ";
        const auto& item = cart.getItems()[i];
        items << item.getProduct().getProductId() << ":" << item.getProduct().getName()
              << " x" << item.getQuantity() << " @" << item.getProduct().getPrice();
    }
    std::ostringstream row;
    row << std::fixed << std::setprecision(2)
        << timestamp() << "," << customer.getCustomerId() << "," << customer.getName()
        << "," << customer.getMembershipType() << "," << cart.getItems().size()
        << "," << summary.subtotal << "," << breakdown.str() << ","
        << summary.discount << "," << summary.finalAmount << "," << items.str() << "\n";
    replaceSafely(path, previous + row.str());
}
void FileManager::displayTransactions(const std::string& path) const {
    std::cout << "\n---------------- TRANSACTION HISTORY ----------------\n";
    std::ifstream file(path);
    if (!file) { std::cout << "No transactions yet.\n"; return; }
    std::string line;
    int count = 0;
    while (std::getline(file, line)) {
        if (line.empty() || line == transactionHeader) continue;
        auto row = columns(line, 10, count + 2);
        ++count;
        std::cout << count << ". " << row[0] << " | " << row[2]
                  << " (" << row[3] << ") | Subtotal Rs. " << row[5]
                  << " | Discount Rs. " << row[7] << " | Paid Rs. " << row[8] << "\n"
                  << "   Items: " << row[9] << "\n";
    }
    if (count == 0) std::cout << "No transactions yet.\n";
}
