#ifndef CARD_PAYMENT_H
#define CARD_PAYMENT_H

#include <string>
#include "Payment.h"

class CardPayment : public Payment {
private:
    std::string lastFourDigits;

public:
    explicit CardPayment(std::string cardDetail);
    bool pay(double amount) override;
    std::string getMethodName() const override;
};

#endif
