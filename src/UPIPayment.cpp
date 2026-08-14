#include <iostream>
#include "UPIPayment.h"

UPIPayment::UPIPayment(std::string upi) : upiId(std::move(upi)) {}

bool UPIPayment::pay(double amount) {
    if (upiId.find('@') == std::string::npos) {
        return false;
    }
    std::cout << "UPI payment of " << amount << " processed via " << upiId << "\n";
    return amount >= 0.0;
}

std::string UPIPayment::getMethodName() const { return "UPI"; }
