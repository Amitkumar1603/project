#include <iostream>
#include "Customer.h"

Customer::Customer() = default;

Customer::Customer(int id, const std::string& uname, const std::string& pwd, const std::string& em, const std::string& ph)
    : User(id, uname, pwd, em, ph) {}

Cart& Customer::getCart() { return cart; }
const Cart& Customer::getCart() const { return cart; }

void Customer::addOrderToHistory(int orderId) { previousOrders.push_back(orderId); }
const std::vector<int>& Customer::getOrderHistory() const { return previousOrders; }

void Customer::displayMenu() {
    std::cout << "Customer Menu:\n"
              << "1. View restaurants\n2. View menu and search food\n3. Add/Remove items from cart\n"
              << "4. Place order\n5. View previous orders\n6. Rate restaurant\n";
}
