#ifndef USER_H
#define USER_H

#include <string>

class User {
protected:
    int userId;
    std::string username;
    std::string password;
    std::string email;
    std::string phone;

public:
    User();
    User(int id, const std::string& uname, const std::string& pwd, const std::string& em, const std::string& ph);
    virtual ~User();

    int getUserId() const;
    std::string getUsername() const;
    std::string getEmail() const;
    std::string getPhone() const;

    bool validatePassword(const std::string& pwd) const;

    virtual void displayMenu() = 0;
};

#endif
