#ifndef USER_INTERFACE_H
#define USER_INTERFACE_H

#include <string>

class FoodDeliverySystem;
class Customer;
class Restaurant;
class DeliveryPartner;
class Admin;

class UserInterface {
private:
    FoodDeliverySystem& system;

    // Display methods
    void displaySeparator(int width = 50) const;
    void displayHeader(const std::string& title) const;

    // Authentication flows
    Customer* handleCustomerAuth();
    Restaurant* handleRestaurantAuth();
    DeliveryPartner* handleDeliveryPartnerAuth();
    Admin* handleAdminAuth();

    // Customer dashboard
    void customerDashboard(Customer& customer);
    void viewRestaurants(Customer& customer) const;
    void viewMenu(Customer& customer) const;
    void searchFood(Customer& customer) const;
    void addItemToCart(Customer& customer) const;
    void removeItemFromCart(Customer& customer) const;
    void viewCart(Customer& customer) const;
    void placeOrder(Customer& customer);
    void viewMyOrders(Customer& customer) const;

    // Restaurant dashboard
    void restaurantDashboard(Restaurant& restaurant);
    void viewOrders(Restaurant& restaurant) const;
    void acceptOrder(Restaurant& restaurant);
    void rejectOrder(Restaurant& restaurant);
    void addMenuItem(Restaurant& restaurant);
    void removeMenuItem(Restaurant& restaurant);
    void updateItemPrice(Restaurant& restaurant);
    void viewTodaysSales(Restaurant& restaurant) const;

    // Delivery Partner dashboard
    void deliveryPartnerDashboard(DeliveryPartner& partner);
    void viewAssignedOrders(DeliveryPartner& partner) const;
    void acceptDelivery(DeliveryPartner& partner);
    void markDelivered(DeliveryPartner& partner);
    void viewEarnings(DeliveryPartner& partner) const;

    // Admin dashboard
    void adminDashboard(Admin& admin);
    void addRestaurant(Admin& admin);
    void removeRestaurant(Admin& admin);
    void addDeliveryPartner(Admin& admin);
    void viewAllCustomers() const;
    void viewReports() const;
    void viewTotalRevenue() const;

public:
    UserInterface(FoodDeliverySystem& sys);
    void run();
};

#endif
