#include "Order.h"

Order::Order()
    : orderId(0), customerId(0), restaurantId(0), deliveryPartnerId(0), totalAmount(0.0), status(OrderStatus::PLACED) {}

Order::Order(int id,
             int custId,
             int restId,
             const std::vector<std::pair<MenuItem, int>>& orderItems,
             double total,
             const std::string& paymentType)
    : orderId(id),
      customerId(custId),
      restaurantId(restId),
      deliveryPartnerId(0),
      items(orderItems),
      totalAmount(total),
      paymentMethod(paymentType),
      status(OrderStatus::PLACED) {}

int Order::getOrderId() const { return orderId; }
int Order::getCustomerId() const { return customerId; }
int Order::getRestaurantId() const { return restaurantId; }
int Order::getDeliveryPartnerId() const { return deliveryPartnerId; }
double Order::getTotalAmount() const { return totalAmount; }
std::string Order::getPaymentMethod() const { return paymentMethod; }
OrderStatus Order::getStatus() const { return status; }
const std::vector<std::pair<MenuItem, int>>& Order::getItems() const { return items; }

void Order::setStatus(OrderStatus newStatus) { status = newStatus; }

void Order::assignDeliveryPartner(int partnerId) {
    deliveryPartnerId = partnerId;
    status = OrderStatus::ASSIGNED;
}

std::string Order::getStatusString() const {
    switch (status) {
        case OrderStatus::PLACED:
            return "PLACED";
        case OrderStatus::ACCEPTED:
            return "ACCEPTED";
        case OrderStatus::REJECTED:
            return "REJECTED";
        case OrderStatus::ASSIGNED:
            return "ASSIGNED";
        case OrderStatus::DELIVERED:
            return "DELIVERED";
    }
    return "UNKNOWN";
}
