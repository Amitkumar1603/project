#include <algorithm>
#include <iostream>
#include "DeliveryPartner.h"

DeliveryPartner::DeliveryPartner() : earnings(0.0) {}

DeliveryPartner::DeliveryPartner(int id, const std::string& uname, const std::string& pwd, const std::string& em, const std::string& ph)
    : User(id, uname, pwd, em, ph), earnings(0.0) {}

void DeliveryPartner::assignOrder(int orderId) { assignedOrders.push_back(orderId); }

bool DeliveryPartner::completeOrder(int orderId, double earning) {
    auto it = std::find(assignedOrders.begin(), assignedOrders.end(), orderId);
    if (it == assignedOrders.end()) {
        return false;
    }
    assignedOrders.erase(it);
    earnings += earning;
    return true;
}

const std::vector<int>& DeliveryPartner::getAssignedOrders() const { return assignedOrders; }
double DeliveryPartner::getEarnings() const { return earnings; }

void DeliveryPartner::displayMenu() {
    std::cout << "Delivery Partner Menu:\n"
              << "1. Accept delivery\n2. Mark delivered\n3. View earnings\n";
}
