#include <iostream>
#include <iomanip>
#include <sstream>
#include <limits>
#include "UserInterface.h"
#include "FoodDeliverySystem.h"
#include "Customer.h"
#include "Restaurant.h"
#include "DeliveryPartner.h"
#include "Admin.h"
#include "Payment.h"
#include "Logger.h"

UserInterface::UserInterface(FoodDeliverySystem& sys) : system(sys) {}

void UserInterface::displaySeparator(int width) const {
    for (int i = 0; i < width; ++i) {
        std::cout << "=";
    }
    std::cout << "\n";
}

void UserInterface::displayHeader(const std::string& title) const {
    displaySeparator(50);
    std::cout << std::setw(50 - title.length() / 2) << title << "\n";
    displaySeparator(50);
}

void UserInterface::run() {
    system.seedSampleData();
    Logger::getInstance().log("Application started");

    while (true) {
        displayHeader("FOOD DELIVERY SYSTEM");
        std::cout << "\n1 Register\n";
        std::cout << "2 Login\n";
        std::cout << "3 Exit\n";
        std::cout << "\nChoose: ";

        int choice;
        std::cin >> choice;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        if (choice == 1) {
            std::string username, password, email, phone;
            std::cout << "\n--- Customer Registration ---\n";
            std::cout << "Username: ";
            std::getline(std::cin, username);
            std::cout << "Password: ";
            std::getline(std::cin, password);
            std::cout << "Email: ";
            std::getline(std::cin, email);
            std::cout << "Phone: ";
            std::getline(std::cin, phone);

            Customer* customer = system.registerCustomer(username, password, email, phone);
            if (customer) {
                std::cout << "\n✓ Registration successful!\n";
                Logger::getInstance().log("Customer registered: " + username);
                customerDashboard(*customer);
            } else {
                std::cout << "\n✗ Registration failed!\n";
            }
        } else if (choice == 2) {
            std::cout << "\n1 Customer\n";
            std::cout << "2 Restaurant\n";
            std::cout << "3 Delivery Partner\n";
            std::cout << "4 Admin\n";
            std::cout << "\nLogin as: ";

            int loginChoice;
            std::cin >> loginChoice;
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

            if (loginChoice == 1) {
                Customer* customer = handleCustomerAuth();
                if (customer) {
                    customerDashboard(*customer);
                }
            } else if (loginChoice == 2) {
                Restaurant* restaurant = handleRestaurantAuth();
                if (restaurant) {
                    restaurantDashboard(*restaurant);
                }
            } else if (loginChoice == 3) {
                DeliveryPartner* partner = handleDeliveryPartnerAuth();
                if (partner) {
                    deliveryPartnerDashboard(*partner);
                }
            } else if (loginChoice == 4) {
                Admin* admin = handleAdminAuth();
                if (admin) {
                    adminDashboard(*admin);
                }
            }
        } else if (choice == 3) {
            std::cout << "\nThank you for using Food Delivery System!\n";
            Logger::getInstance().log("Application closed");
            break;
        } else {
            std::cout << "\n✗ Invalid choice! Try again.\n";
        }
    }
}

Customer* UserInterface::handleCustomerAuth() {
    std::string username, password;
    std::cout << "\n--- Customer Login ---\n";
    std::cout << "Username: ";
    std::getline(std::cin, username);
    std::cout << "Password: ";
    std::getline(std::cin, password);

    Customer* customer = system.loginCustomer(username, password);
    if (customer) {
        std::cout << "\n✓ Login successful!\n";
        Logger::getInstance().log("Customer logged in: " + username);
    } else {
        std::cout << "\n✗ Invalid email or password!\n";
    }
    return customer;
}

Restaurant* UserInterface::handleRestaurantAuth() {
    std::string username, password;
    std::cout << "\n--- Restaurant Login ---\n";
    std::cout << "Username: ";
    std::getline(std::cin, username);
    std::cout << "Password: ";
    std::getline(std::cin, password);

    Restaurant* restaurant = system.loginRestaurant(username, password);
    if (restaurant) {
        std::cout << "\n✓ Login successful!\n";
        Logger::getInstance().log("Restaurant logged in: " + username);
    } else {
        std::cout << "\n✗ Invalid email or password!\n";
    }
    return restaurant;
}

DeliveryPartner* UserInterface::handleDeliveryPartnerAuth() {
    std::string username, password;
    std::cout << "\n--- Delivery Partner Login ---\n";
    std::cout << "Username: ";
    std::getline(std::cin, username);
    std::cout << "Password: ";
    std::getline(std::cin, password);

    DeliveryPartner* partner = system.loginDeliveryPartner(username, password);
    if (partner) {
        std::cout << "\n✓ Login successful!\n";
        Logger::getInstance().log("Delivery Partner logged in: " + username);
    } else {
        std::cout << "\n✗ Invalid email or password!\n";
    }
    return partner;
}

Admin* UserInterface::handleAdminAuth() {
    std::string username, password;
    std::cout << "\n--- Admin Login ---\n";
    std::cout << "Username: ";
    std::getline(std::cin, username);
    std::cout << "Password: ";
    std::getline(std::cin, password);

    Admin* admin = system.loginAdmin(username, password);
    if (admin) {
        std::cout << "\n✓ Login successful!\n";
        Logger::getInstance().log("Admin logged in: " + username);
    } else {
        std::cout << "\n✗ Invalid email or password!\n";
    }
    return admin;
}

void UserInterface::customerDashboard(Customer& customer) {
    while (true) {
        displayHeader("CUSTOMER MENU");
        std::cout << "\n1 View Restaurants\n";
        std::cout << "2 View Menu\n";
        std::cout << "3 Search Food\n";
        std::cout << "4 Add Item To Cart\n";
        std::cout << "5 Remove Item\n";
        std::cout << "6 View Cart\n";
        std::cout << "7 Place Order\n";
        std::cout << "8 View My Orders\n";
        std::cout << "9 Logout\n";
        std::cout << "\nChoose: ";

        int choice;
        std::cin >> choice;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        if (choice == 1) {
            viewRestaurants(customer);
        } else if (choice == 2) {
            viewMenu(customer);
        } else if (choice == 3) {
            searchFood(customer);
        } else if (choice == 4) {
            addItemToCart(customer);
        } else if (choice == 5) {
            removeItemFromCart(customer);
        } else if (choice == 6) {
            viewCart(customer);
        } else if (choice == 7) {
            placeOrder(customer);
        } else if (choice == 8) {
            viewMyOrders(customer);
        } else if (choice == 9) {
            std::cout << "\n✓ Logged out successfully!\n";
            Logger::getInstance().log("Customer logged out: " + customer.getUsername());
            break;
        } else {
            std::cout << "\n✗ Invalid choice! Try again.\n";
        }
    }
}

void UserInterface::viewRestaurants(Customer& customer) const {
    (void)customer;
    const auto& restaurants = system.getRestaurants();

    std::cout << "\n";
    displayHeader("AVAILABLE RESTAURANTS");

    if (restaurants.empty()) {
        std::cout << "No restaurants available.\n";
        return;
    }

    int index = 1;
    for (const auto& rest : restaurants) {
        std::cout << index << ". " << rest.getRestaurantName()
                  << " (Rating: " << std::fixed << std::setprecision(1) << rest.getAverageRating() << "/5)\n";
        index++;
    }
}

void UserInterface::viewMenu(Customer& customer) const {
    (void)customer;
    const auto& restaurants = system.getRestaurants();

    if (restaurants.empty()) {
        std::cout << "\nNo restaurants available.\n";
        return;
    }

    std::cout << "\n";
    displayHeader("SELECT RESTAURANT");

    int index = 1;
    for (const auto& rest : restaurants) {
        std::cout << index << ". " << rest.getRestaurantName() << "\n";
        index++;
    }

    std::cout << "\nEnter restaurant number (0 to cancel): ";
    int choice;
    std::cin >> choice;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    if (choice < 1 ||
        static_cast<std::size_t>(choice) > restaurants.size()) {
        std::cout << "\n✗ Invalid choice!\n";
        return;
    }

    const auto& menu = restaurants[static_cast<std::size_t>(choice - 1)].getMenu();
    std::cout << "\n" << restaurants[static_cast<std::size_t>(choice - 1)].getRestaurantName() << " Menu:\n";
    displaySeparator(50);

    if (menu.empty()) {
        std::cout << "No items available.\n";
        return;
    }

    for (const auto& item : menu) {
        std::cout << "ID: " << item.getItemId() << " | "
                  << item.getName() << " | ₹" << std::fixed << std::setprecision(2) << item.getPrice() << "\n";
    }
}

void UserInterface::searchFood(Customer& customer) const {
    (void)customer;
    std::cout << "\nEnter food name to search: ";
    std::string keyword;
    std::getline(std::cin, keyword);

    const auto& results = system.searchFood(keyword);

    std::cout << "\n";
    displayHeader("SEARCH RESULTS");

    if (results.empty()) {
        std::cout << "No items found.\n";
        return;
    }

    for (const auto& item : results) {
        std::cout << "ID: " << item->getItemId() << " | "
                  << item->getName() << " | ₹" << std::fixed << std::setprecision(2) << item->getPrice() << "\n";
    }
}

void UserInterface::addItemToCart(Customer& customer) const {
    const auto& restaurants = system.getRestaurants();

    if (restaurants.empty()) {
        std::cout << "\nNo restaurants available.\n";
        return;
    }

    std::cout << "\n";
    displayHeader("SELECT RESTAURANT");

    int index = 1;
    for (const auto& rest : restaurants) {
        std::cout << index << ". " << rest.getRestaurantName() << "\n";
        index++;
    }

    std::cout << "\nEnter restaurant number: ";
    int restChoice;
    std::cin >> restChoice;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    if (restChoice < 1 ||
        static_cast<std::size_t>(restChoice) > restaurants.size()) {
        std::cout << "\n✗ Invalid choice!\n";
        return;
    }

    const auto& menu = restaurants[static_cast<std::size_t>(restChoice - 1)].getMenu();
    if (menu.empty()) {
        std::cout << "\nNo items available.\n";
        return;
    }

    std::cout << "\nAvailable items:\n";
    for (const auto& item : menu) {
        std::cout << item.getItemId() << ". " << item.getName() << " - ₹" << std::fixed << std::setprecision(2) << item.getPrice() << "\n";
    }

    std::cout << "\nEnter item ID: ";
    int itemId;
    std::cin >> itemId;

    std::cout << "Enter quantity: ";
    int quantity;
    std::cin >> quantity;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    const MenuItem* item = restaurants[static_cast<std::size_t>(restChoice - 1)].findItem(itemId);
    if (item) {
        customer.getCart().addItem(*item, quantity);
        std::cout << "\n✓ Item added to cart!\n";
    } else {
        std::cout << "\n✗ Item not found!\n";
    }
}

void UserInterface::removeItemFromCart(Customer& customer) const {
    const auto& cartItems = customer.getCart().getItems();

    if (cartItems.empty()) {
        std::cout << "\nCart is empty!\n";
        return;
    }

    std::cout << "\n";
    displayHeader("CART ITEMS");

    for (const auto& pair : cartItems) {
        std::cout << "ID: " << pair.first.getItemId() << " | "
                  << pair.first.getName() << " (Qty: " << pair.second << ")\n";
    }

    std::cout << "\nEnter item ID to remove: ";
    int itemId;
    std::cin >> itemId;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    if (customer.getCart().removeItem(itemId)) {
        std::cout << "\n✓ Item removed!\n";
    } else {
        std::cout << "\n✗ Item not found in cart!\n";
    }
}

void UserInterface::viewCart(Customer& customer) const {
    const auto& cartItems = customer.getCart().getItems();

    std::cout << "\n";
    displayHeader("YOUR CART");

    if (cartItems.empty()) {
        std::cout << "Cart is empty.\n";
        return;
    }

    double total = 0;
    for (const auto& pair : cartItems) {
        double itemTotal = pair.first.getPrice() * pair.second;
        std::cout << pair.first.getName() << " x" << pair.second
                  << " @ ₹" << std::fixed << std::setprecision(2) << pair.first.getPrice()
                  << " = ₹" << itemTotal << "\n";
        total += itemTotal;
    }

    displaySeparator(50);
    std::cout << "Total: ₹" << std::fixed << std::setprecision(2) << total << "\n";
}

void UserInterface::placeOrder(Customer& customer) {
    const auto& cartItems = customer.getCart().getItems();

    if (cartItems.empty()) {
        std::cout << "\n✗ Cart is empty! Add items first.\n";
        return;
    }

    std::cout << "\n";
    displayHeader("SELECT PAYMENT METHOD");

    std::cout << "1 Cash\n";
    std::cout << "2 Card\n";
    std::cout << "3 UPI\n";
    std::cout << "\nChoose: ";

    int paymentChoice;
    std::cin >> paymentChoice;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    std::string paymentMethod;
    std::string detail;

    if (paymentChoice == 1) {
        paymentMethod = "Cash";
    } else if (paymentChoice == 2) {
        paymentMethod = "Card";
        std::cout << "Enter card number: ";
        std::getline(std::cin, detail);
    } else if (paymentChoice == 3) {
        paymentMethod = "UPI";
        std::cout << "Enter UPI ID: ";
        std::getline(std::cin, detail);
    } else {
        std::cout << "\n✗ Invalid choice!\n";
        return;
    }

    // Get restaurant ID from first item in cart
    // Note: Simplified - assumes single restaurant order
    const auto& restaurants = system.getRestaurants();
    if (restaurants.empty()) {
        std::cout << "\n✗ No restaurant available!\n";
        return;
    }

    int restaurantId = restaurants[0].getUserId();

    auto payment = PaymentFactory::createPayment(paymentMethod, detail);
    int orderId = system.placeOrder(customer, restaurantId, std::move(payment));

    if (orderId > 0) {
        std::cout << "\n";
        displayHeader("ORDER PLACED SUCCESSFULLY");
        std::cout << "Order ID: " << orderId << "\n";
        std::cout << "Restaurant: " << restaurants[0].getRestaurantName() << "\n";
        std::cout << "Total: ₹" << std::fixed << std::setprecision(2) << customer.getCart().getTotalAmount() << "\n";
        std::cout << "Payment: " << paymentMethod << "\n";
        std::cout << "Status: Pending\n";
        displaySeparator(50);
        Logger::getInstance().log("Order placed: " + std::to_string(orderId));
    } else {
        std::cout << "\n✗ Order placement failed!\n";
    }
}

void UserInterface::viewMyOrders(Customer& customer) const {
    const auto& orderIds = customer.getOrderHistory();
    const auto& orders = system.getOrders();

    std::cout << "\n";
    displayHeader("YOUR ORDERS");

    if (orderIds.empty()) {
        std::cout << "No orders yet.\n";
        return;
    }

    for (int orderId : orderIds) {
        if (orders.count(orderId)) {
            const Order& order = orders.at(orderId);
            std::cout << "Order ID: " << order.getOrderId()
                      << " | Status: " << order.getStatusString()
                      << " | Total: ₹" << std::fixed << std::setprecision(2) << order.getTotalAmount() << "\n";
        }
    }
}

void UserInterface::restaurantDashboard(Restaurant& restaurant) {
    while (true) {
        displayHeader("RESTAURANT MENU");
        std::cout << "\n1 View Orders\n";
        std::cout << "2 Accept Order\n";
        std::cout << "3 Reject Order\n";
        std::cout << "4 Add Menu Item\n";
        std::cout << "5 Remove Menu Item\n";
        std::cout << "6 Update Item Price\n";
        std::cout << "7 View Today's Sales\n";
        std::cout << "8 Logout\n";
        std::cout << "\nChoose: ";

        int choice;
        std::cin >> choice;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        if (choice == 1) {
            viewOrders(restaurant);
        } else if (choice == 2) {
            acceptOrder(restaurant);
        } else if (choice == 3) {
            rejectOrder(restaurant);
        } else if (choice == 4) {
            addMenuItem(restaurant);
        } else if (choice == 5) {
            removeMenuItem(restaurant);
        } else if (choice == 6) {
            updateItemPrice(restaurant);
        } else if (choice == 7) {
            viewTodaysSales(restaurant);
        } else if (choice == 8) {
            std::cout << "\n✓ Logged out successfully!\n";
            Logger::getInstance().log("Restaurant logged out: " + restaurant.getUsername());
            break;
        } else {
            std::cout << "\n✗ Invalid choice! Try again.\n";
        }
    }
}

void UserInterface::viewOrders(Restaurant& restaurant) const {
    const auto& orderIds = restaurant.getTodaysOrders();
    const auto& orders = system.getOrders();

    std::cout << "\n";
    displayHeader("TODAY'S ORDERS");

    if (orderIds.empty()) {
        std::cout << "No orders yet.\n";
        return;
    }

    for (int orderId : orderIds) {
        if (orders.count(orderId)) {
            const Order& order = orders.at(orderId);
            std::cout << "Order ID: " << order.getOrderId()
                      << " | Status: " << order.getStatusString()
                      << " | Total: ₹" << std::fixed << std::setprecision(2) << order.getTotalAmount() << "\n";
        }
    }
}

void UserInterface::acceptOrder(Restaurant& restaurant) {
    const auto& orderIds = restaurant.getTodaysOrders();
    const auto& orders = system.getOrders();

    if (orderIds.empty()) {
        std::cout << "\nNo orders to accept.\n";
        return;
    }

    std::cout << "\n";
    displayHeader("PENDING ORDERS");

    for (int orderId : orderIds) {
        if (orders.count(orderId)) {
            const Order& order = orders.at(orderId);
            if (order.getStatus() == OrderStatus::PLACED) {
                std::cout << orderId << ". Order #" << order.getOrderId()
                          << " - ₹" << std::fixed << std::setprecision(2) << order.getTotalAmount() << "\n";
            }
        }
    }

    std::cout << "\nEnter order ID to accept: ";
    int orderId;
    std::cin >> orderId;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    if (system.acceptOrder(restaurant.getUserId(), orderId)) {
        std::cout << "\n✓ Order accepted!\n";
        Logger::getInstance().log("Order accepted: " + std::to_string(orderId));
    } else {
        std::cout << "\n✗ Could not accept order!\n";
    }
}

void UserInterface::rejectOrder(Restaurant& restaurant) {
    const auto& orderIds = restaurant.getTodaysOrders();
    const auto& orders = system.getOrders();

    if (orderIds.empty()) {
        std::cout << "\nNo orders to reject.\n";
        return;
    }

    std::cout << "\n";
    displayHeader("PENDING ORDERS");

    for (int orderId : orderIds) {
        if (orders.count(orderId)) {
            const Order& order = orders.at(orderId);
            if (order.getStatus() == OrderStatus::PLACED) {
                std::cout << orderId << ". Order #" << order.getOrderId() << "\n";
            }
        }
    }

    std::cout << "\nEnter order ID to reject: ";
    int orderId;
    std::cin >> orderId;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    if (system.rejectOrder(restaurant.getUserId(), orderId)) {
        std::cout << "\n✓ Order rejected!\n";
        Logger::getInstance().log("Order rejected: " + std::to_string(orderId));
    } else {
        std::cout << "\n✗ Could not reject order!\n";
    }
}

void UserInterface::addMenuItem(Restaurant& restaurant) {
    std::cout << "\n";
    displayHeader("ADD MENU ITEM");

    std::string name;
    double price;

    std::cout << "Item name: ";
    std::getline(std::cin, name);
    std::cout << "Price: ₹";
    std::cin >> price;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    int itemId = system.generateMenuItemId();
    MenuItem newItem(itemId, name, price);
    restaurant.addMenuItem(newItem);

    std::cout << "\n✓ Item added successfully!\n";
    Logger::getInstance().log("Menu item added: " + name);
}

void UserInterface::removeMenuItem(Restaurant& restaurant) {
    const auto& menu = restaurant.getMenu();

    if (menu.empty()) {
        std::cout << "\nNo items to remove.\n";
        return;
    }

    std::cout << "\n";
    displayHeader("CURRENT MENU");

    for (const auto& item : menu) {
        std::cout << "ID: " << item.getItemId() << " | " << item.getName()
                  << " - ₹" << std::fixed << std::setprecision(2) << item.getPrice() << "\n";
    }

    std::cout << "\nEnter item ID to remove: ";
    int itemId;
    std::cin >> itemId;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    if (restaurant.removeMenuItem(itemId)) {
        std::cout << "\n✓ Item removed!\n";
        Logger::getInstance().log("Menu item removed: " + std::to_string(itemId));
    } else {
        std::cout << "\n✗ Item not found!\n";
    }
}

void UserInterface::updateItemPrice(Restaurant& restaurant) {
    const auto& menu = restaurant.getMenu();

    if (menu.empty()) {
        std::cout << "\nNo items to update.\n";
        return;
    }

    std::cout << "\n";
    displayHeader("CURRENT MENU");

    for (const auto& item : menu) {
        std::cout << "ID: " << item.getItemId() << " | " << item.getName()
                  << " - ₹" << std::fixed << std::setprecision(2) << item.getPrice() << "\n";
    }

    std::cout << "\nEnter item ID: ";
    int itemId;
    std::cin >> itemId;

    std::cout << "Enter new price: ₹";
    double newPrice;
    std::cin >> newPrice;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    if (restaurant.updatePrice(itemId, newPrice)) {
        std::cout << "\n✓ Price updated!\n";
        Logger::getInstance().log("Item price updated: " + std::to_string(itemId));
    } else {
        std::cout << "\n✗ Item not found!\n";
    }
}

void UserInterface::viewTodaysSales(Restaurant& restaurant) const {
    const auto& orderIds = restaurant.getTodaysOrders();
    const auto& orders = system.getOrders();

    std::cout << "\n";
    displayHeader("TODAY'S SALES");

    double totalSales = 0;
    int completedOrders = 0;

    for (int orderId : orderIds) {
        if (orders.count(orderId)) {
            const Order& order = orders.at(orderId);
            totalSales += order.getTotalAmount();
            if (order.getStatus() == OrderStatus::DELIVERED) {
                completedOrders++;
            }
        }
    }

    std::cout << "Total Orders: " << orderIds.size() << "\n";
    std::cout << "Completed Orders: " << completedOrders << "\n";
    std::cout << "Total Sales: ₹" << std::fixed << std::setprecision(2) << totalSales << "\n";
}

void UserInterface::deliveryPartnerDashboard(DeliveryPartner& partner) {
    while (true) {
        displayHeader("DELIVERY PARTNER MENU");
        std::cout << "\n1 View Assigned Orders\n";
        std::cout << "2 Accept Delivery\n";
        std::cout << "3 Mark Delivered\n";
        std::cout << "4 View Earnings\n";
        std::cout << "5 Logout\n";
        std::cout << "\nChoose: ";

        int choice;
        std::cin >> choice;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        if (choice == 1) {
            viewAssignedOrders(partner);
        } else if (choice == 2) {
            acceptDelivery(partner);
        } else if (choice == 3) {
            markDelivered(partner);
        } else if (choice == 4) {
            viewEarnings(partner);
        } else if (choice == 5) {
            std::cout << "\n✓ Logged out successfully!\n";
            Logger::getInstance().log("Delivery Partner logged out: " + partner.getUsername());
            break;
        } else {
            std::cout << "\n✗ Invalid choice! Try again.\n";
        }
    }
}

void UserInterface::viewAssignedOrders(DeliveryPartner& partner) const {
    const auto& orderIds = partner.getAssignedOrders();
    const auto& orders = system.getOrders();

    std::cout << "\n";
    displayHeader("ASSIGNED ORDERS");

    if (orderIds.empty()) {
        std::cout << "No orders assigned.\n";
        return;
    }

    for (int orderId : orderIds) {
        if (orders.count(orderId)) {
            const Order& order = orders.at(orderId);
            std::cout << "Order ID: " << order.getOrderId()
                      << " | Status: " << order.getStatusString()
                      << " | Total: ₹" << std::fixed << std::setprecision(2) << order.getTotalAmount() << "\n";
        }
    }
}

void UserInterface::acceptDelivery(DeliveryPartner& partner) {
    const auto& orderIds = partner.getAssignedOrders();
    const auto& orders = system.getOrders();

    if (orderIds.empty()) {
        std::cout << "\nNo orders to accept.\n";
        return;
    }

    std::cout << "\n";
    displayHeader("AVAILABLE DELIVERIES");

    for (int orderId : orderIds) {
        if (orders.count(orderId)) {
            const Order& order = orders.at(orderId);
            if (order.getStatus() == OrderStatus::ASSIGNED) {
                std::cout << orderId << ". Order #" << order.getOrderId() << "\n";
            }
        }
    }

    std::cout << "\nEnter order ID to accept: ";
    int orderId;
    std::cin >> orderId;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    std::cout << "\n✓ Delivery accepted! En route to customer.\n";
    Logger::getInstance().log("Delivery accepted: " + std::to_string(orderId));
}

void UserInterface::markDelivered(DeliveryPartner& partner) {
    const auto& orderIds = partner.getAssignedOrders();
    const auto& orders = system.getOrders();

    if (orderIds.empty()) {
        std::cout << "\nNo deliveries to complete.\n";
        return;
    }

    std::cout << "\n";
    displayHeader("ACTIVE DELIVERIES");

    for (int orderId : orderIds) {
        if (orders.count(orderId)) {
            const Order& order = orders.at(orderId);
            if (order.getStatus() == OrderStatus::ASSIGNED) {
                std::cout << orderId << ". Order #" << order.getOrderId() << "\n";
            }
        }
    }

    std::cout << "\nEnter order ID to mark delivered: ";
    int orderId;
    std::cin >> orderId;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    if (system.markDelivered(orderId)) {
        std::cout << "\n✓ Order marked as delivered!\n";
        partner.completeOrder(orderId, 50.0);
        Logger::getInstance().log("Order delivered: " + std::to_string(orderId));
    } else {
        std::cout << "\n✗ Could not mark delivery!\n";
    }
}

void UserInterface::viewEarnings(DeliveryPartner& partner) const {
    std::cout << "\n";
    displayHeader("YOUR EARNINGS");
    std::cout << "Total Earnings: ₹" << std::fixed << std::setprecision(2) << partner.getEarnings() << "\n";
    std::cout << "Deliveries Completed: " << partner.getAssignedOrders().size() << "\n";
}

void UserInterface::adminDashboard(Admin& admin) {
    while (true) {
        displayHeader("ADMIN MENU");
        std::cout << "\n1 Add Restaurant\n";
        std::cout << "2 Remove Restaurant\n";
        std::cout << "3 Add Delivery Partner\n";
        std::cout << "4 View All Customers\n";
        std::cout << "5 View Reports\n";
        std::cout << "6 Total Revenue\n";
        std::cout << "7 Logout\n";
        std::cout << "\nChoose: ";

        int choice;
        std::cin >> choice;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        if (choice == 1) {
            addRestaurant(admin);
        } else if (choice == 2) {
            removeRestaurant(admin);
        } else if (choice == 3) {
            addDeliveryPartner(admin);
        } else if (choice == 4) {
            viewAllCustomers();
        } else if (choice == 5) {
            viewReports();
        } else if (choice == 6) {
            viewTotalRevenue();
        } else if (choice == 7) {
            std::cout << "\n✓ Logged out successfully!\n";
            Logger::getInstance().log("Admin logged out: " + admin.getUsername());
            break;
        } else {
            std::cout << "\n✗ Invalid choice! Try again.\n";
        }
    }
}

void UserInterface::addRestaurant(Admin& admin) {
    (void)admin;
    std::cout << "\n";
    displayHeader("ADD RESTAURANT");

    std::string username, password, email, phone, name;

    std::cout << "Username: ";
    std::getline(std::cin, username);
    std::cout << "Password: ";
    std::getline(std::cin, password);
    std::cout << "Email: ";
    std::getline(std::cin, email);
    std::cout << "Phone: ";
    std::getline(std::cin, phone);
    std::cout << "Restaurant Name: ";
    std::getline(std::cin, name);

    if (system.adminAddRestaurant(username, password, name, email, phone)) {
        std::cout << "\n✓ Restaurant added successfully!\n";
        Logger::getInstance().log("Restaurant added: " + name);
    } else {
        std::cout << "\n✗ Could not add restaurant!\n";
    }
}

void UserInterface::removeRestaurant(Admin& admin) {
    (void)admin;
    const auto& restaurants = system.getRestaurants();

    if (restaurants.empty()) {
        std::cout << "\nNo restaurants to remove.\n";
        return;
    }

    std::cout << "\n";
    displayHeader("SELECT RESTAURANT");

    int index = 1;
    for (const auto& rest : restaurants) {
        std::cout << index << ". " << rest.getRestaurantName() << "\n";
        index++;
    }

    std::cout << "\nEnter restaurant number: ";
    int choice;
    std::cin >> choice;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    if (choice < 1 ||
        static_cast<std::size_t>(choice) > restaurants.size()) {
        std::cout << "\n✗ Invalid choice!\n";
        return;
    }

    if (system.adminRemoveRestaurant(restaurants[static_cast<std::size_t>(choice - 1)].getUserId())) {
        std::cout << "\n✓ Restaurant removed!\n";
        Logger::getInstance().log("Restaurant removed: " + std::to_string(restaurants[static_cast<std::size_t>(choice - 1)].getUserId()));
    } else {
        std::cout << "\n✗ Could not remove restaurant!\n";
    }
}

void UserInterface::addDeliveryPartner(Admin& admin) {
    (void)admin;
    std::cout << "\n";
    displayHeader("ADD DELIVERY PARTNER");

    std::string username, password, email, phone;

    std::cout << "Username: ";
    std::getline(std::cin, username);
    std::cout << "Password: ";
    std::getline(std::cin, password);
    std::cout << "Email: ";
    std::getline(std::cin, email);
    std::cout << "Phone: ";
    std::getline(std::cin, phone);

    if (system.adminAddDeliveryPartner(username, password, email, phone)) {
        std::cout << "\n✓ Delivery Partner added successfully!\n";
        Logger::getInstance().log("Delivery Partner added: " + username);
    } else {
        std::cout << "\n✗ Could not add delivery partner!\n";
    }
}

void UserInterface::viewAllCustomers() const {
    const auto& customers = system.getCustomers();

    std::cout << "\n";
    displayHeader("ALL CUSTOMERS");

    if (customers.empty()) {
        std::cout << "No customers registered.\n";
        return;
    }

    for (const auto& customer : customers) {
        std::cout << "ID: " << customer.getUserId() << " | "
                  << customer.getUsername() << " | "
                  << customer.getEmail() << "\n";
    }
}

void UserInterface::viewReports() const {
    std::cout << "\n";
    displayHeader("SYSTEM REPORTS");
    std::cout << "Reports feature coming soon.\n";
}

void UserInterface::viewTotalRevenue() const {
    const auto& orders = system.getOrders();
    double totalRevenue = 0;

    for (const auto& pair : orders) {
        totalRevenue += pair.second.getTotalAmount();
    }

    std::cout << "\n";
    displayHeader("TOTAL REVENUE");
    std::cout << "Total Revenue: ₹" << std::fixed << std::setprecision(2) << totalRevenue << "\n";
    std::cout << "Total Orders: " << orders.size() << "\n";
}
