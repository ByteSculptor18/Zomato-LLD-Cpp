#ifndef PAYMENT_STRATEGY_FACTORY_H
#define PAYMENT_STRATEGY_FACTORY_H

#include "E:\AAAALLLLL\System\Zomato_Basic\Strategy\PaymentStrategy.h"
#include "E:\AAAALLLLL\System\Zomato_Basic\Strategy\UpiPaymentStrategy.h"
#include "E:\AAAALLLLL\System\Zomato_Basic\Strategy\CreditCardPaymentStrategy.h"
#include <string>

class PaymentStrategyFactory {
public:
    static PaymentStrategy* getPaymentStrategy(std::string type, std::string data) {
        if (type == "UPI") {
            // data here could be the UPI ID
            return new UpiPaymentStrategy(data);
        } else if (type == "CARD") {
            // data here could be the Card Number
            return new CreditCardPaymentStrategy(data);
        }
        return nullptr;
    }
};

#endif