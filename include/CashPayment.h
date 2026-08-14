#ifndef CASH_PAYMENT_H
#define CASH_PAYMENT_H

#include "Payment.h"

class CashPayment : public Payment {
public:
    bool pay(double amount) override;
    std::string getMethodName() const override;
};

#endif
