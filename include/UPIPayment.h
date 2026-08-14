#ifndef UPI_PAYMENT_H
#define UPI_PAYMENT_H

#include <string>
#include "Payment.h"

class UPIPayment : public Payment {
private:
    std::string upiId;

public:
    explicit UPIPayment(std::string upi);
    bool pay(double amount) override;
    std::string getMethodName() const override;
};

#endif
