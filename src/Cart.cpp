#include "Cart.h"

void Cart::addItem(const MenuItem& item, int quantity) {
    if (quantity <= 0) {
        return;
    }
    for (auto& existing : items) {
        if (existing.first.getItemId() == item.getItemId()) {
            existing.second += quantity;
            return;
        }
    }
    items.push_back({item, quantity});
}

bool Cart::removeItem(int itemId) {
    for (auto it = items.begin(); it != items.end(); ++it) {
        if (it->first.getItemId() == itemId) {
            items.erase(it);
            return true;
        }
    }
    return false;
}

void Cart::clear() { items.clear(); }

bool Cart::empty() const { return items.empty(); }

double Cart::getTotalAmount() const {
    double total = 0.0;
    for (const auto& item : items) {
        total += item.first.getPrice() * item.second;
    }
    return total;
}

const std::vector<std::pair<MenuItem, int>>& Cart::getItems() const { return items; }
