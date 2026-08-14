#include <iostream>
#include "CashPayment.h"

bool CashPayment::pay(double amount) {
    std::cout << "Cash payment collected: " << amount << "\n";
    return amount >= 0.0;
}

std::string CashPayment::getMethodName() const { return "Cash"; }
