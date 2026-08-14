#ifndef MENU_ITEM_H
#define MENU_ITEM_H

#include <string>

class MenuItem {
private:
    int itemId;
    std::string name;
    double price;

public:
    MenuItem();
    MenuItem(int id, const std::string& itemName, double itemPrice);

    int getItemId() const;
    std::string getName() const;
    double getPrice() const;

    void setPrice(double newPrice);
};

#endif
