#ifndef OOP_GUI_MAINWINDOW_H
#define OOP_GUI_MAINWINDOW_H

#include "Shop.h"
#include "Cart.h"
#include <QMainWindow>
#include <optional>

class QStackedWidget;
class QTableWidget;
class QLabel;
class QPushButton;

// Simple, menu-driven Qt interface for the existing C++ course project.
class MainWindow : public QMainWindow {
public:
    explicit MainWindow(QWidget* parent = nullptr);

private:
    Shop shop;
    Cart cart;
    QStackedWidget* pages = nullptr;
    QTableWidget* catalogue = nullptr;
    QTableWidget* checkoutProducts = nullptr;
    QTableWidget* cartTable = nullptr;
    QTableWidget* ownerProducts = nullptr;
    QTableWidget* ownerMembers = nullptr;
    QTableWidget* ownerTransactions = nullptr;
    QLabel* cartTotal = nullptr;
    QLabel* inventoryHeading = nullptr;
    QLabel* memberHeading = nullptr;
    QPushButton* inventoryAction = nullptr;
    QPushButton* memberAction = nullptr;
    int inventoryMode = 0; // 0: view, 1: update stock, 2: delete

    QWidget* makeWelcomePage();
    QWidget* makeCustomerMenuPage();
    QWidget* makeOwnerMenuPage();
    QWidget* makeCataloguePage();
    QWidget* makeCheckoutPage();
    QWidget* makeInventoryPage();
    QWidget* makeMembersPage();
    QWidget* makeTransactionsPage();

    void openOwner();
    void openCustomer();
    void openOwnerInventory(int mode);
    void openOwnerMembers(bool editStatus);
    void refreshProducts();
    void refreshCart();
    void refreshMembers();
    void refreshTransactions();
    int selectedId(QTableWidget* table) const;
    void addToCart();
    void removeFromCart();
    std::optional<Customer> askCustomer();
    void checkout();
    void addProduct();
    void updateStock();
    void deleteProduct();
    void registerMember();
    void toggleMembership();
};

#endif
