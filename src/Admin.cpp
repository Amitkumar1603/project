#include <iostream>
#include "Admin.h"

Admin::Admin() = default;

Admin::Admin(int id, const std::string& uname, const std::string& pwd, const std::string& em, const std::string& ph)
    : User(id, uname, pwd, em, ph) {}

void Admin::displayMenu() {
    std::cout << "Admin Menu:\n"
              << "1. Add/Remove restaurant\n2. Add delivery partner\n3. View reports\n4. View all users\n";
}
