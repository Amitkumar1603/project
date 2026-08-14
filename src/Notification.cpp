#include <iostream>
#include "Notification.h"

void Notification::send(const std::string& receiver, const std::string& message) {
    std::cout << "[Notification] To " << receiver << ": " << message << "\n";
}
