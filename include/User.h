#ifndef USER_H
#define USER_H

#include <string>

using namespace std;

class User
{
protected:
    int userId;
    string username;
    string password;
    string email;
    string phone;

public:
    User();
    User(int id, string uname, string pwd, string em, string ph);
    virtual ~User();

    int getUserId() const;
    string getUsername() const;
    string getEmail() const;
    string getPhone() const;
    
    bool validatePassword(string pwd) const;
    
    virtual void displayMenu() = 0;
};

#endif
