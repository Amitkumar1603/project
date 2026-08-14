#ifndef CART_H
#define CART_H

#include <vector>
#include <utility>
#include "MenuItem.h"

class Cart {
private:
    std::vector<std::pair<MenuItem, int>> items;

public:
    void addItem(const MenuItem& item, int quantity = 1);
    bool removeItem(int itemId);
    void clear();

    bool empty() const;
    double getTotalAmount() const;
    const std::vector<std::pair<MenuItem, int>>& getItems() const;
};

#endif
