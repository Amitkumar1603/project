#ifndef ORDER_H
#define ORDER_H

#include <string>
#include <vector>
#include <utility>
#include "MenuItem.h"

enum class OrderStatus {
    PLACED,
    ACCEPTED,
    REJECTED,
    ASSIGNED,
    DELIVERED
};

class Order {
private:
    int orderId;
    int customerId;
    int restaurantId;
    int deliveryPartnerId;
    std::vector<std::pair<MenuItem, int>> items;
    double totalAmount;
    std::string paymentMethod;
    OrderStatus status;

public:
    Order();
    Order(int id,
          int custId,
          int restId,
          const std::vector<std::pair<MenuItem, int>>& orderItems,
          double total,
          const std::string& paymentType);

    int getOrderId() const;
    int getCustomerId() const;
    int getRestaurantId() const;
    int getDeliveryPartnerId() const;
    double getTotalAmount() const;
    std::string getPaymentMethod() const;
    OrderStatus getStatus() const;
    const std::vector<std::pair<MenuItem, int>>& getItems() const;

    void setStatus(OrderStatus newStatus);
    void assignDeliveryPartner(int partnerId);
    std::string getStatusString() const;
};

#endif
