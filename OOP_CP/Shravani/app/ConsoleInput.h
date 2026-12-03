#ifndef CONSOLE_INPUT_H
#define CONSOLE_INPUT_H
#include <cctype>
#include <cmath>
#include <iostream>
#include <stdexcept>
#include <string>

namespace ConsoleInput {
using namespace std;
inline string ask(const string& prompt) {
    cout << prompt;
    string result;
    if (!getline(cin, result)) throw runtime_error("Input stream closed.");
    return result;
}
inline int askInt(const string& prompt, int minimum, int maximum) {
    while (true) {
        string value = ask(prompt);
        try {
            size_t end = 0;
            long long number = stoll(value, &end);
            if (end == value.size() && number >= minimum && number <= maximum)
                return static_cast<int>(number);
        } catch (const exception&) { /* Show the same input hint below. */ }
        cout << "Enter a whole number from " << minimum << " to " << maximum << ".\n";
    }
}
inline double askPrice(const string& prompt) {
    while (true) {
        string value = ask(prompt);
        try {
            size_t end = 0;
            double amount = stod(value, &end);
            if (end == value.size() && isfinite(amount) && amount >= 0 && amount <= 1000000000)
                return amount;
        } catch (const exception&) { /* Prompt again. */ }
        cout << "Enter a finite, non-negative price (maximum Rs. 1,000,000,000).\n";
    }
}
inline bool askYesNo(const string& prompt) {
    while (true) {
        string value = ask(prompt + " (y/n): ");
        for (char& ch : value) ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
        if (value == "y" || value == "yes") return true;
        if (value == "n" || value == "no") return false;
        cout << "Please enter y or n.\n";
    }
}
inline string askRequired(const string& prompt) {
    while (true) {
        string value = ask(prompt);
        const auto first = value.find_first_not_of(" \t");
        if (first != string::npos) {
            const auto last = value.find_last_not_of(" \t");
            value = value.substr(first, last - first + 1);
            if (value.find_first_of(",\r\n") == string::npos) return value;
        }
        cout << "This field is required and cannot contain commas.\n";
    }
}


} // namespace ConsoleInput
#endif
 