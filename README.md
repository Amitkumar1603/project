# Food Delivery System (C++17)

A fully functional, menu-driven Food Delivery System built in C++17 using Object-Oriented Programming (OOP), SOLID principles, and design patterns.

---

## 📋 Project Overview

This is an interactive console application that simulates a real-world food delivery platform. The system supports multiple user roles (Customers, Restaurants, Delivery Partners, and Admins) with role-specific dashboards and features.

### Key Highlights
- **Menu-Driven Console UI**: Interactive, user-friendly interface for all operations
- **Multiple User Roles**: Customers, Restaurants, Delivery Partners, Admins
- **Order Management**: Complete order lifecycle from placement to delivery
- **Payment Processing**: Multiple payment methods (Cash, Card, UPI)
- **Rating System**: Customers can rate restaurants
- **Logging System**: All actions are logged for tracking and debugging
- **C++17 Features**: Modern C++ with std::unique_ptr, STL containers

---

## 🏗️ Folder Structure

```
project/
├── include/           # Header files (.h)
│   ├── User.h
│   ├── Customer.h
│   ├── Restaurant.h
│   ├── DeliveryPartner.h
│   ├── Admin.h
│   ├── MenuItem.h
│   ├── Cart.h
│   ├── Order.h
│   ├── Payment.h
│   ├── CashPayment.h
│   ├── CardPayment.h
│   ├── UPIPayment.h
│   ├── FoodDeliverySystem.h
│   ├── Logger.h
│   ├── Notification.h
│   └── UserInterface.h
├── src/               # Implementation files (.cpp)
│   ├── User.cpp
│   ├── Customer.cpp
│   ├── Restaurant.cpp
│   ├── DeliveryPartner.cpp
│   ├── Admin.cpp
│   ├── MenuItem.cpp
│   ├── Cart.cpp
│   ├── Order.cpp
│   ├── FoodDeliverySystem.cpp
│   ├── Logger.cpp
│   ├── Notification.cpp
│   └── UserInterface.cpp
├── data/              # Data storage (logs, files)
├── main.cpp           # Application entry point
├── Makefile           # Build configuration
├── README.md          # This file
└── .gitignore         # Git ignore rules
```

---

## 🎯 Features

### 1. Customer Features
- **Register & Login**: Create account and authenticate
- **View Restaurants**: Browse all available restaurants
- **View Menu**: See items and prices for each restaurant
- **Search Food**: Find items by name across all restaurants
- **Cart Management**:
  - Add items with quantity
  - Remove items
  - View cart with total amount
  - Clear cart
- **Place Order**: Select payment method and place order
- **View Order History**: Track all previous orders
- **View Order Status**: Check current order status

### 2. Restaurant Features
- **View Orders**: See all orders received
- **Accept/Reject Orders**: Manage incoming orders
- **Menu Management**:
  - Add new menu items
  - Remove existing items
  - Update item prices
- **Today's Sales**: View sales metrics and order count
- **Rating System**: Receive and view customer ratings

### 3. Delivery Partner Features
- **View Assigned Orders**: See all assigned deliveries
- **Accept Delivery**: Accept delivery assignments
- **Mark Delivered**: Complete delivery and earn commission
- **View Earnings**: Track total earnings from deliveries

### 4. Admin Features
- **Add Restaurant**: Register new restaurants
- **Remove Restaurant**: Deactivate restaurants
- **Add Delivery Partner**: Register delivery personnel
- **View All Customers**: See registered customers
- **View Reports**: System analytics (coming soon)
- **Total Revenue**: View total system revenue

---

## 🎓 OOP Concepts Used

### 1. **Inheritance**
```
User (Base Class)
├── Customer
├── Restaurant
├── DeliveryPartner
└── Admin
```

### 2. **Polymorphism**
- **Virtual Functions**: `displayMenu()` overridden in each user type
- **Strategy Pattern**: Payment processing with different payment methods

### 3. **Encapsulation**
- Private member variables with public accessors
- Data hiding and controlled access

### 4. **Abstraction**
- Abstract base classes for Payment types
- Clear interfaces for system components

---

## 🔧 SOLID Principles Implementation

### 1. **Single Responsibility Principle (SRP)**
- Each class has one reason to change
- `Cart` handles only cart operations
- `Order` manages order details
- `Logger` handles logging only

### 2. **Open/Closed Principle (OCP)**
- Payment system is open for extension (new payment types)
- Closed for modification (new payment methods don't change existing code)

### 3. **Liskov Substitution Principle (LSP)**
- All Payment subclasses (Cash, Card, UPI) are interchangeable
- User subclasses can be used anywhere User* is expected

### 4. **Interface Segregation Principle (ISP)**
- Payment interface is minimal and focused
- Clients don't depend on unnecessary methods

### 5. **Dependency Inversion Principle (DIP)**
- System depends on abstractions (Payment interface)
- Not on concrete implementations
- PaymentFactory creates payments without exposing concrete classes

---

## 🎨 Design Patterns

### 1. **Singleton Pattern**
```cpp
Logger& Logger::getInstance() {
    static Logger instance;
    return instance;
}
```
- Ensures only one Logger instance exists
- Thread-safe implementation with static local variable

### 2. **Factory Pattern**
```cpp
std::unique_ptr<Payment> PaymentFactory::createPayment(
    const std::string& method, 
    const std::string& detail
);
```
- Creates Payment objects based on method type
- Decouples client code from concrete payment classes

### 3. **Strategy Pattern**
- Payment processing strategies:
  - CashPayment
  - CardPayment
  - UPIPayment
- Client code uses Payment interface, not concrete strategies

---

## 💾 Build Instructions

### Prerequisites
- **Compiler**: GCC 7.0+ or Clang 5.0+ (C++17 support required)
- **Make**: GNU Make or compatible
- **OS**: Linux/Unix/MacOS (Windows with MinGW/WSL)

### Compile

```bash
make
```

This will:
1. Compile all source files in `src/` and `main.cpp`
2. Link all object files
3. Create executable: `food_delivery_system`

### Clean Build

```bash
make clean
make
```

---

## 🚀 Running the Application

```bash
./food_delivery_system
```

### Sample Credentials

**Admin Login**
```
Username: admin
Password: admin123
```

**Restaurant Logins**
```
Username: resto1      |  Username: resto2
Password: rest123     |  Password: rest123
```

**Delivery Partner Login**
```
Username: dp1
Password: dp123
```

**Sample Customers**
- Create new account via Registration option

---

## 📊 Application Flow

### Main Menu
```
==================================================
FOOD DELIVERY SYSTEM
==================================================

1 Register
2 Login
3 Exit

Choose:
```

### After Login
- **Customer**: See Customer Dashboard
- **Restaurant**: See Restaurant Dashboard
- **Delivery Partner**: See Delivery Partner Dashboard
- **Admin**: See Admin Dashboard

### Order Flow
```
Customer Places Order
        ↓
Restaurant Receives Order
        ↓
Restaurant Accepts/Rejects
        ↓
System Assigns Delivery Partner
        ↓
Partner Accepts Delivery
        ↓
Partner Marks Delivered
        ↓
Order Completed
```

---

## 🔒 Const Correctness

The codebase follows const correctness:
```cpp
// Const parameters
void addItem(const MenuItem& item, int quantity = 1);

// Const member functions
const std::vector<MenuItem>& getMenu() const;
double getAverageRating() const;

// Const references
const auto& restaurants = system.getRestaurants();
```

---

## 🧠 Smart Pointers

Modern memory management with smart pointers:
```cpp
// Unique ownership of Payment objects
std::unique_ptr<Payment> payment = 
    PaymentFactory::createPayment("UPI", "user@upi");

// Automatic cleanup when out of scope
int orderId = system.placeOrder(customer, restId, std::move(payment));
```

---

## 📝 Code Quality

### Standards Followed
- **C++17 Standard**: Modern C++ features
- **Naming Conventions**: PascalCase for classes, camelCase for variables
- **Comments**: Clear, meaningful comments for complex logic
- **Function Length**: Short, focused functions (max 50 lines)
- **DRY Principle**: No duplicate code

### Example Function Structure
```cpp
// Single responsibility
void viewRestaurants(Customer& customer) const {
    const auto& restaurants = system.getRestaurants();
    
    displayHeader("AVAILABLE RESTAURANTS");
    
    if (restaurants.empty()) {
        std::cout << "No restaurants available.\n";
        return;
    }
    
    // Display logic
    for (const auto& rest : restaurants) {
        // Display each restaurant
    }
}
```

---

## 🛠️ Exception Handling

All user inputs are validated:
```cpp
if (choice < 1 || choice > restaurants.size()) {
    std::cout << "\n✗ Invalid choice!\n";
    return;
}
```

The application handles:
- Invalid menu choices
- Invalid login credentials
- Empty cart operations
- Non-existent resources
- Invalid numerical inputs

---

## 📜 Logging System

All major actions are logged to `data/system.log`:
```
[Timestamp] Customer registered: john_doe
[Timestamp] Customer logged in: john_doe
[Timestamp] Order placed: 1
[Timestamp] Order accepted: 1
[Timestamp] Order delivered: 1
[Timestamp] Customer logged out: john_doe
```

---

## 🔄 User Notifications

System sends notifications for:
- Order placement confirmation
- Order acceptance/rejection
- Order assignment to delivery partner
- Order delivery completion

---

## 📈 Future Improvements

1. **Persistent Storage**
   - Save users, restaurants, orders to database
   - Load data on application startup

2. **Advanced Features**
   - Real-time order tracking
   - Multiple orders per restaurant per customer
   - Promo codes and discounts
   - Customer reviews and detailed ratings

3. **Performance**
   - Database integration (SQLite/MySQL)
   - Caching for frequently accessed data
   - Async order processing

4. **Security**
   - Password encryption/hashing
   - Role-based access control
   - Secure payment gateway integration

5. **UI Improvements**
   - Graphical interface (Qt/GTK)
   - Web-based frontend (HTML/CSS/JS)

---

## 📄 License

MIT License - See LICENSE file for details

---

## 👨‍💻 Development

Built with clean code principles and professional software engineering practices.

### Compiler Flags Used
```makefile
-std=c++17      # C++17 standard
-Wall           # All warnings
-Wextra         # Extra warnings
-Werror         # Treat warnings as errors
-Iinclude       # Include path
```

---

## ❓ FAQ

**Q: How do I register as a customer?**
A: Choose "Register" from the main menu, enter details, and your account is created.

**Q: Can I modify an order after placement?**
A: Not currently. This is a future enhancement.

**Q: Where are logs stored?**
A: All logs are saved to `data/system.log`

**Q: What happens if I choose an invalid option?**
A: The system displays an error message and asks you to try again.

---

## 🤝 Contributing

Feel free to fork, modify, and improve this project!

---

**Last Updated**: August 2026
**C++ Standard**: C++17
**Build System**: GNU Make
