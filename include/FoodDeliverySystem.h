#ifndef FOOD_DELIVERY_SYSTEM_H
#define FOOD_DELIVERY_SYSTEM_H

#include <unordered_map>
#include <vector>
#include "Admin.h"
#include "Customer.h"
#include "DeliveryPartner.h"
#include "Order.h"
#include "Payment.h"
#include "Restaurant.h"

class FoodDeliverySystem {
private:
    std::vector<Customer> customers;
    std::vector<Restaurant> restaurants;
    std::vector<DeliveryPartner> deliveryPartners;
    std::vector<Admin> admins;
    std::unordered_map<int, Order> orders;

    int nextUserId;
    int nextMenuItemId;
    int nextOrderId;

public:
    FoodDeliverySystem();

    void seedSampleData();

    Customer* registerCustomer(const std::string& username,
                               const std::string& password,
                               const std::string& email,
                               const std::string& phone);
    Customer* loginCustomer(const std::string& username, const std::string& password);
    Restaurant* loginRestaurant(const std::string& username, const std::string& password);
    DeliveryPartner* loginDeliveryPartner(const std::string& username, const std::string& password);
    Admin* loginAdmin(const std::string& username, const std::string& password);

    const std::vector<Restaurant>& getRestaurants() const;
    std::vector<const MenuItem*> searchFood(const std::string& keyword) const;

    int placeOrder(Customer& customer, int restaurantId, std::unique_ptr<Payment> payment);
    bool acceptOrder(int restaurantId, int orderId);
    bool rejectOrder(int restaurantId, int orderId);
    bool assignDelivery(int orderId, int partnerId);
    bool markDelivered(int orderId);
    bool rateRestaurant(int customerId, int restaurantId, int rating);

    bool adminAddRestaurant(const std::string& loginName,
                            const std::string& password,
                            const std::string& name,
                            const std::string& email,
                            const std::string& phone);
    bool adminRemoveRestaurant(int restaurantId);
    bool adminAddDeliveryPartner(const std::string& username,
                                 const std::string& password,
                                 const std::string& email,
                                 const std::string& phone);

    const std::unordered_map<int, Order>& getOrders() const;
    const std::vector<Customer>& getCustomers() const;
    const std::vector<DeliveryPartner>& getDeliveryPartners() const;
    const std::vector<Admin>& getAdmins() const;

    int generateMenuItemId();
};

#endif
