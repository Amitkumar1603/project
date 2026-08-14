#include "MenuItem.h"

MenuItem::MenuItem() : itemId(0), price(0.0) {}

MenuItem::MenuItem(int id, const std::string& itemName, double itemPrice)
    : itemId(id), name(itemName), price(itemPrice) {}

int MenuItem::getItemId() const { return itemId; }
std::string MenuItem::getName() const { return name; }
double MenuItem::getPrice() const { return price; }

void MenuItem::setPrice(double newPrice) { price = newPrice; }
