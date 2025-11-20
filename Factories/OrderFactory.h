
#ifndef ORDER_FACTORY_H
#define ORDER_FACTORY_H

#include "E:\AAAALLLLL\System\Zomato_Basic\Models\Order.h"
#include "E:\AAAALLLLL\System\Zomato_Basic\Models\Cart.h"
#include "E:\AAAALLLLL\System\Zomato_Basic\Models\Resturant.h"
#include "E:\AAAALLLLL\System\Zomato_Basic\Strategy\PaymentStrategy.h"
#include <vector>
#include <string>
using namespace std;

class OrderFactory {
public:
    virtual Order* createOrder(User* user, Cart* cart, Restaurant* restaurant, const vector<MenuItem>& menuItems,
                                PaymentStrategy* paymentStrategy, double totalCost, const string& orderType) = 0;
    virtual ~OrderFactory() {}
};

#endif // ORDER_FACTORY_H
