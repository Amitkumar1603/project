#include <iostream>
#include "FoodDeliverySystem.h"

int main() {
    FoodDeliverySystem system;
    system.seedSampleData();

    Customer* customer = system.registerCustomer("amit", "pwd123", "amit@example.com", "9999999999");
    if (!customer) {
        customer = system.loginCustomer("amit", "pwd123");
    }

    if (!customer) {
        std::cout << "Unable to continue without customer login.\n";
        return 1;
    }

    const auto& restaurants = system.getRestaurants();
    if (restaurants.empty()) {
        std::cout << "No restaurants available.\n";
        return 0;
    }

    const Restaurant& selected = restaurants.front();
    if (selected.getMenu().empty()) {
        std::cout << "No menu available.\n";
        return 0;
    }

    customer->getCart().addItem(selected.getMenu().front(), 2);

    auto payment = PaymentFactory::createPayment("UPI", "amit@upi");
    int orderId = system.placeOrder(*customer, selected.getUserId(), std::move(payment));

    if (orderId == 0) {
        std::cout << "Order placement failed.\n";
        return 1;
    }

    system.acceptOrder(selected.getUserId(), orderId);

    const auto& partners = system.getDeliveryPartners();
    if (!partners.empty()) {
        system.assignDelivery(orderId, partners.front().getUserId());
        system.markDelivered(orderId);
    }

    system.rateRestaurant(customer->getUserId(), selected.getUserId(), 5);

    std::cout << "Order " << orderId << " final status: "
              << system.getOrders().at(orderId).getStatusString() << "\n";

    return 0;
}
