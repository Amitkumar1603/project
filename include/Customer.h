#ifndef CUSTOMER_H
#define CUSTOMER_H

#include <vector>
#include "User.h"
#include "Cart.h"

class Customer : public User {
private:
    Cart cart;
    std::vector<int> previousOrders;

public:
    Customer();
    Customer(int id, const std::string& uname, const std::string& pwd, const std::string& em, const std::string& ph);

    Cart& getCart();
    const Cart& getCart() const;
    void addOrderToHistory(int orderId);
    const std::vector<int>& getOrderHistory() const;

    void displayMenu() override;
};

#endif
