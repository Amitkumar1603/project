#include <algorithm>
#include <iostream>
#include "Restaurant.h"

Restaurant::Restaurant() : totalRating(0.0), ratingCount(0) {}

Restaurant::Restaurant(int id,
                       const std::string& loginName,
                       const std::string& pwd,
                       const std::string& em,
                       const std::string& ph,
                       const std::string& name)
    : User(id, loginName, pwd, em, ph), restaurantName(name), totalRating(0.0), ratingCount(0) {}

std::string Restaurant::getRestaurantName() const { return restaurantName; }
const std::vector<MenuItem>& Restaurant::getMenu() const { return menu; }

void Restaurant::addMenuItem(const MenuItem& item) { menu.push_back(item); }

bool Restaurant::removeMenuItem(int itemId) {
    auto it = std::remove_if(menu.begin(), menu.end(), [itemId](const MenuItem& item) {
        return item.getItemId() == itemId;
    });
    if (it == menu.end()) {
        return false;
    }
    menu.erase(it, menu.end());
    return true;
}

bool Restaurant::updatePrice(int itemId, double newPrice) {
    for (auto& item : menu) {
        if (item.getItemId() == itemId) {
            item.setPrice(newPrice);
            return true;
        }
    }
    return false;
}

const MenuItem* Restaurant::findItem(int itemId) const {
    for (const auto& item : menu) {
        if (item.getItemId() == itemId) {
            return &item;
        }
    }
    return nullptr;
}

void Restaurant::addOrderForToday(int orderId) { todaysOrders.push_back(orderId); }
const std::vector<int>& Restaurant::getTodaysOrders() const { return todaysOrders; }

void Restaurant::addRating(int rating) {
    if (rating < 1 || rating > 5) {
        return;
    }
    totalRating += rating;
    ++ratingCount;
}

double Restaurant::getAverageRating() const {
    if (ratingCount == 0) {
        return 0.0;
    }
    return totalRating / ratingCount;
}

void Restaurant::displayMenu() {
    std::cout << "Restaurant Menu:\n"
              << "1. Add/Remove food items\n2. Update price\n3. Accept/Reject orders\n4. View today's orders\n";
}
