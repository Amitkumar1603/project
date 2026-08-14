#ifndef DELIVERY_PARTNER_H
#define DELIVERY_PARTNER_H

#include <vector>
#include "User.h"

class DeliveryPartner : public User {
private:
    std::vector<int> assignedOrders;
    double earnings;

public:
    DeliveryPartner();
    DeliveryPartner(int id, const std::string& uname, const std::string& pwd, const std::string& em, const std::string& ph);

    void assignOrder(int orderId);
    bool completeOrder(int orderId, double earning);
    const std::vector<int>& getAssignedOrders() const;
    double getEarnings() const;

    void displayMenu() override;
};

#endif
