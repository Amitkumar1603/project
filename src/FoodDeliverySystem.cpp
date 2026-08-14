#include <algorithm>
#include <cctype>
#include <sstream>
#include "FoodDeliverySystem.h"
#include "CardPayment.h"
#include "CashPayment.h"
#include "Logger.h"
#include "Notification.h"
#include "UPIPayment.h"

namespace {
std::string toLower(std::string value) {
    std::transform(value.begin(), value.end(), value.begin(), [](unsigned char ch) {
        return static_cast<char>(std::tolower(ch));
    });
    return value;
}
}

std::unique_ptr<Payment> PaymentFactory::createPayment(const std::string& method, const std::string& detail) {
    std::string normalized = toLower(method);
    if (normalized == "cash") {
        return std::make_unique<CashPayment>();
    }
    if (normalized == "card") {
        return std::make_unique<CardPayment>(detail);
    }
    if (normalized == "upi") {
        return std::make_unique<UPIPayment>(detail);
    }
    return nullptr;
}

FoodDeliverySystem::FoodDeliverySystem() : nextUserId(1), nextMenuItemId(1), nextOrderId(1) {}

void FoodDeliverySystem::seedSampleData() {
    admins.emplace_back(nextUserId++, "admin", "admin123", "admin@fds.com", "1111111111");

    restaurants.emplace_back(nextUserId++, "resto1", "rest123", "resto1@fds.com", "2222222222", "Spice House");
    restaurants.back().addMenuItem(MenuItem(generateMenuItemId(), "Paneer Tikka", 220.0));
    restaurants.back().addMenuItem(MenuItem(generateMenuItemId(), "Veg Biryani", 180.0));

    restaurants.emplace_back(nextUserId++, "resto2", "rest123", "resto2@fds.com", "3333333333", "Urban Bites");
    restaurants.back().addMenuItem(MenuItem(generateMenuItemId(), "Burger", 140.0));
    restaurants.back().addMenuItem(MenuItem(generateMenuItemId(), "Fries", 90.0));

    deliveryPartners.emplace_back(nextUserId++, "dp1", "dp123", "dp1@fds.com", "4444444444");
}

Customer* FoodDeliverySystem::registerCustomer(const std::string& uname,
                                               const std::string& pwd,
                                               const std::string& em,
                                               const std::string& ph) {
    auto duplicate = std::find_if(customers.begin(), customers.end(), [&](const Customer& customer) {
        return customer.getUsername() == uname;
    });
    if (duplicate != customers.end()) {
        return nullptr;
    }

    customers.emplace_back(nextUserId++, uname, pwd, em, ph);
    Logger::getInstance().log("Customer registered: " + uname);
    return &customers.back();
}

Customer* FoodDeliverySystem::loginCustomer(const std::string& uname, const std::string& pwd) {
    for (auto& customer : customers) {
        if (customer.getUsername() == uname && customer.validatePassword(pwd)) {
            return &customer;
        }
    }
    return nullptr;
}

Restaurant* FoodDeliverySystem::loginRestaurant(const std::string& uname, const std::string& pwd) {
    for (auto& restaurant : restaurants) {
        if (restaurant.getUsername() == uname && restaurant.validatePassword(pwd)) {
            return &restaurant;
        }
    }
    return nullptr;
}

DeliveryPartner* FoodDeliverySystem::loginDeliveryPartner(const std::string& uname, const std::string& pwd) {
    for (auto& partner : deliveryPartners) {
        if (partner.getUsername() == uname && partner.validatePassword(pwd)) {
            return &partner;
        }
    }
    return nullptr;
}

Admin* FoodDeliverySystem::loginAdmin(const std::string& uname, const std::string& pwd) {
    for (auto& admin : admins) {
        if (admin.getUsername() == uname && admin.validatePassword(pwd)) {
            return &admin;
        }
    }
    return nullptr;
}

const std::vector<Restaurant>& FoodDeliverySystem::getRestaurants() const { return restaurants; }

std::vector<const MenuItem*> FoodDeliverySystem::searchFood(const std::string& keyword) const {
    std::vector<const MenuItem*> results;
    std::string query = toLower(keyword);

    for (const auto& restaurant : restaurants) {
        for (const auto& item : restaurant.getMenu()) {
            if (toLower(item.getName()).find(query) != std::string::npos) {
                results.push_back(&item);
            }
        }
    }
    return results;
}

int FoodDeliverySystem::placeOrder(Customer& customer, int restaurantId, std::unique_ptr<Payment> payment) {
    if (!payment || customer.getCart().empty()) {
        return 0;
    }

    auto restaurantIt = std::find_if(restaurants.begin(), restaurants.end(), [&](const Restaurant& restaurant) {
        return restaurant.getUserId() == restaurantId;
    });
    if (restaurantIt == restaurants.end()) {
        return 0;
    }

    double amount = customer.getCart().getTotalAmount();
    if (!payment->pay(amount)) {
        return 0;
    }

    int orderId = nextOrderId++;
    Order order(orderId,
                customer.getUserId(),
                restaurantId,
                customer.getCart().getItems(),
                amount,
                payment->getMethodName());
    orders[orderId] = order;

    customer.addOrderToHistory(orderId);
    customer.getCart().clear();
    restaurantIt->addOrderForToday(orderId);

    Logger::getInstance().log("Order placed: " + std::to_string(orderId));
    Notification::send(customer.getUsername(), "Order " + std::to_string(orderId) + " placed successfully.");
    return orderId;
}

bool FoodDeliverySystem::acceptOrder(int restaurantId, int orderId) {
    auto it = orders.find(orderId);
    if (it == orders.end() || it->second.getRestaurantId() != restaurantId) {
        return false;
    }
    it->second.setStatus(OrderStatus::ACCEPTED);
    return true;
}

bool FoodDeliverySystem::rejectOrder(int restaurantId, int orderId) {
    auto it = orders.find(orderId);
    if (it == orders.end() || it->second.getRestaurantId() != restaurantId) {
        return false;
    }
    it->second.setStatus(OrderStatus::REJECTED);
    return true;
}

bool FoodDeliverySystem::assignDelivery(int orderId, int partnerId) {
    auto orderIt = orders.find(orderId);
    if (orderIt == orders.end()) {
        return false;
    }

    auto partnerIt = std::find_if(deliveryPartners.begin(), deliveryPartners.end(), [&](const DeliveryPartner& partner) {
        return partner.getUserId() == partnerId;
    });
    if (partnerIt == deliveryPartners.end()) {
        return false;
    }

    orderIt->second.assignDeliveryPartner(partnerId);
    partnerIt->assignOrder(orderId);
    return true;
}

bool FoodDeliverySystem::markDelivered(int orderId) {
    auto orderIt = orders.find(orderId);
    if (orderIt == orders.end()) {
        return false;
    }

    auto partnerIt = std::find_if(deliveryPartners.begin(), deliveryPartners.end(), [&](const DeliveryPartner& partner) {
        return partner.getUserId() == orderIt->second.getDeliveryPartnerId();
    });
    if (partnerIt == deliveryPartners.end()) {
        return false;
    }

    if (!partnerIt->completeOrder(orderId, 30.0)) {
        return false;
    }

    orderIt->second.setStatus(OrderStatus::DELIVERED);
    Logger::getInstance().log("Order delivered: " + std::to_string(orderId));
    return true;
}

bool FoodDeliverySystem::rateRestaurant(int customerId, int restaurantId, int rating) {
    auto customerIt = std::find_if(customers.begin(), customers.end(), [&](const Customer& customer) {
        return customer.getUserId() == customerId;
    });
    if (customerIt == customers.end() || rating < 1 || rating > 5) {
        return false;
    }

    auto restaurantIt = std::find_if(restaurants.begin(), restaurants.end(), [&](const Restaurant& restaurant) {
        return restaurant.getUserId() == restaurantId;
    });
    if (restaurantIt == restaurants.end()) {
        return false;
    }

    restaurantIt->addRating(rating);
    return true;
}

bool FoodDeliverySystem::adminAddRestaurant(const std::string& loginName,
                                            const std::string& password,
                                            const std::string& name,
                                            const std::string& email,
                                            const std::string& phone) {
    restaurants.emplace_back(nextUserId++, loginName, password, email, phone, name);
    return true;
}

bool FoodDeliverySystem::adminRemoveRestaurant(int restaurantId) {
    auto it = std::remove_if(restaurants.begin(), restaurants.end(), [&](const Restaurant& restaurant) {
        return restaurant.getUserId() == restaurantId;
    });
    if (it == restaurants.end()) {
        return false;
    }
    restaurants.erase(it, restaurants.end());
    return true;
}

bool FoodDeliverySystem::adminAddDeliveryPartner(const std::string& uname,
                                                 const std::string& pwd,
                                                 const std::string& em,
                                                 const std::string& ph) {
    deliveryPartners.emplace_back(nextUserId++, uname, pwd, em, ph);
    return true;
}

const std::unordered_map<int, Order>& FoodDeliverySystem::getOrders() const { return orders; }
const std::vector<Customer>& FoodDeliverySystem::getCustomers() const { return customers; }
const std::vector<DeliveryPartner>& FoodDeliverySystem::getDeliveryPartners() const { return deliveryPartners; }
const std::vector<Admin>& FoodDeliverySystem::getAdmins() const { return admins; }

int FoodDeliverySystem::generateMenuItemId() { return nextMenuItemId++; }
