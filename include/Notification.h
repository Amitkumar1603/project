#ifndef NOTIFICATION_H
#define NOTIFICATION_H

#include <string>

class Notification {
public:
    static void send(const std::string& receiver, const std::string& message);
};

#endif
