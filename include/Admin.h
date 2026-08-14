#ifndef ADMIN_H
#define ADMIN_H

#include "User.h"

class Admin : public User {
public:
    Admin();
    Admin(int id, const std::string& uname, const std::string& pwd, const std::string& em, const std::string& ph);

    void displayMenu() override;
};

#endif
