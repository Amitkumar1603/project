#include "User.h"

User::User() : userId(0) {}

User::User(int id, const std::string& uname, const std::string& pwd, const std::string& em, const std::string& ph)
    : userId(id), username(uname), password(pwd), email(em), phone(ph) {}

User::~User() = default;

int User::getUserId() const { return userId; }
std::string User::getUsername() const { return username; }
std::string User::getEmail() const { return email; }
std::string User::getPhone() const { return phone; }

bool User::validatePassword(const std::string& pwd) const { return password == pwd; }
