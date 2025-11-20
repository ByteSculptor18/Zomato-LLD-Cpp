#ifndef NOW_ORDER_FACTORY_H
#define NOW_ORDER_FACTORY_H

#include "OrderFactory.h"
#include "E:\AAAALLLLL\System\Zomato_Basic\Models\DeliveryOrder.h"
#include "E:\AAAALLLLL\System\Zomato_Basic\Models\PickupOrder.h"
#include "E:\AAAALLLLL\System\Zomato_Basic\Utils\TimeUtils.h"
#include "E:\AAAALLLLL\System\Zomato_Basic\Services\NotificationService.h" // <--- Don't forget to include this!

using namespace std;

class NowOrderFactory : public OrderFactory {
public:
    Order* createOrder(User* user, Cart* cart, Restaurant* restaurant, const vector<MenuItem>& menuItems,
                       PaymentStrategy* paymentStrategy, double totalCost, const string& orderType) override {
        
        Order* order = nullptr;

        // 1. Instantiate the specific Order type FIRST
        if (orderType == "Delivery") {
            auto deliveryOrder = new DeliveryOrder();
            deliveryOrder->setUserAddress(user->getAddress());
            order = deliveryOrder;
        }
        else {
            auto pickupOrder = new PickupOrder();
            pickupOrder->setRestaurantAddress(restaurant->getLocation());
            order = pickupOrder;
        }

        // 2. NOW it is safe to attach the Observer
        // Note: In a real system, you might want to use a Singleton for NotificationService 
        // instead of 'new' every time to save memory.
        NotificationService* notifService = new NotificationService(); 
        order->attach(notifService); 

        // 3. Set the rest of the properties
        order->setUser(user);
        order->setRestaurant(restaurant);
        order->setItems(menuItems);
        order->setPaymentStrategy(paymentStrategy);
        order->setScheduled(TimeUtils::getCurrentTime());
        order->setTotal(totalCost);
        
        return order;
    }
};

#endif // NOW_ORDER_FACTORY_H