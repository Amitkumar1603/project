#include <iostream>
#include "CardPayment.h"

CardPayment::CardPayment(std::string cardDetail)
    : lastFourDigits(cardDetail.size() > 4 ? cardDetail.substr(cardDetail.size() - 4) : cardDetail) {}

bool CardPayment::pay(double amount) {
    if (lastFourDigits.empty()) {
        return false;
    }
    std::cout << "Card payment of " << amount << " processed for card ending " << lastFourDigits << "\n";
    return amount >= 0.0;
}

std::string CardPayment::getMethodName() const { return "Card"; }
