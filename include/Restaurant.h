#ifndef RESTAURANT_H
#define RESTAURANT_H

#include <vector>
#include "User.h"
#include "MenuItem.h"

class Restaurant : public User {
private:
    std::string restaurantName;
    std::vector<MenuItem> menu;
    std::vector<int> todaysOrders;
    double totalRating;
    int ratingCount;

public:
    Restaurant();
    Restaurant(int id,
               const std::string& loginName,
               const std::string& pwd,
               const std::string& em,
               const std::string& ph,
               const std::string& name);

    std::string getRestaurantName() const;
    const std::vector<MenuItem>& getMenu() const;

    void addMenuItem(const MenuItem& item);
    bool removeMenuItem(int itemId);
    bool updatePrice(int itemId, double newPrice);
    const MenuItem* findItem(int itemId) const;

    void addOrderForToday(int orderId);
    const std::vector<int>& getTodaysOrders() const;

    void addRating(int rating);
    double getAverageRating() const;

    void displayMenu() override;
};

#endif
