#ifndef PAYMENT_H
#define PAYMENT_H

#include <memory>
#include <string>

class Payment {
public:
    virtual ~Payment() = default;
    virtual bool pay(double amount) = 0;
    virtual std::string getMethodName() const = 0;
};

class PaymentFactory {
public:
    static std::unique_ptr<Payment> createPayment(const std::string& method, const std::string& detail = "");
};

#endif
