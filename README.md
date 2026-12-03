# Dynamic Pricing & Discount Rule Engine

**A C++ Retail Billing and Inventory Management System**

A menu-driven retail management application developed using **C++17, Object-Oriented Programming, and Qt Widgets**.

The project automates billing, calculates discounts based on purchase conditions, manages customer memberships, and maintains inventory and transaction records.

# Dynamic Pricing & Discount Rule Engine

Project introduction...

## Application Screenshots

### Main Menu
![Main Menu](screenshots/main-menu.png)

### Customer Menu
![Customer Menu](screenshots/customer-menu.png)

### Shop Owner Menu
![Shop Owner Menu](screenshots/owner-menu.png)

## Features

## Features


**Customer Module**
- View available products and prices
- Add products to a shopping cart
- Generate bills with automatic discounts
- Verify Premium membership
- View itemized invoices

**Shop Owner Module**
- View and add products
- Update inventory stock
- Delete products
- Register and manage memberships
- View transaction history

## Discount System

| Discount | Condition | Rate |
|---|---|---|
| General Discount | Eligible purchases | 5% |
| Bulk Discount | 3 or more units of the same product | 10% |
| Premium Discount | Valid Premium membership | Additional 5% |

Discount settings are maintained in a separate policy file.

## Technologies Used

- **Language:** C++17
- **GUI Framework:** Qt 6 Widgets
- **Build System:** CMake
- **Data Storage:** CSV Files
- **Libraries:** C++ Standard Library (STL)
- **Development Environment:** VS Code, macOS

## Object-Oriented Programming Concepts

- **Encapsulation:** Private data members with controlled public access
- **Abstraction:** Abstract `DiscountRule` class
- **Inheritance:** Specialized discount classes derived from `DiscountRule`
- **Runtime Polymorphism:** Virtual functions for discount calculation
- **Function Overloading:** Multiple product search methods
- **Constructors:** Object initialization and validation
- **Composition:** Integration of managers and pricing components through `Shop`
- **Exception Handling:** Input validation and error management
- **File Handling:** Persistent CSV-based records

## Project Structure

- `Shravani/` — Application integration and customer management
- `Aditi/` — Discount rules and membership operations
- `Shivani/` — Product management, shopping cart and checkout
- `Harsh/` — Pricing engine, file handling and testing
- `GUI/` — Qt Widgets graphical interface
- `run_gui_mac.command` — macOS GUI build and launch script

## Run the Application (macOS)

**Prerequisites:** C++17 compiler, Homebrew, Qt 6 and CMake.

Install dependencies:

```bash
brew install qt cmake
```

From the repository root:

```bash
bash run_gui_mac.command
```

The script builds and launches the Qt desktop application.

## Team Contributions

| Member | Main Responsibilities |
|---|---|
| Shravani Kale | Application integration, customer management, GUI navigation |
| Aditi | Discount rules, membership management and related GUI operations |
| Shivani | Inventory, shopping cart, checkout and customer GUI operations |
| Harsh | Pricing engine, file storage, transaction management and owner GUI operations |

## Project Highlights

- Modular C++ architecture
- Rule-based discount calculation using runtime polymorphism
- Menu-driven desktop GUI
- Separate customer and shop owner operations
- Persistent local data storage
- Reusable classes and components

## Note

This is an academic Object-Oriented Programming course project. Customer and transaction records included for demonstration are sample data. The application does not process real payments.

---

**Course:** Object-Oriented Programming (CS2303)  
**Institution:** Vishwakarma Institute of Technology, Pune