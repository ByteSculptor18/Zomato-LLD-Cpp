#ifndef SCHEDULE_ORDER_FACTORY_H
#define SCHEDULE_ORDER_FACTORY_H

#include "OrderFactory.h"
#include "../Models/DeliveryOrder.h"
#include "../Models/PickupOrder.h"
#include "../Services/NotificationService.h"

using namespace std;

class ScheduleOrderFactory : public OrderFactory {
private:
    string scheduleTime;

public:
    // Constructor to accept the time (e.g., "Tomorrow 8 PM")
    ScheduleOrderFactory(string time) : scheduleTime(time) {}

    Order* createOrder(User* user, Cart* cart, Restaurant* restaurant, const vector<MenuItem>& menuItems,
                       PaymentStrategy* paymentStrategy, double totalCost, const string& orderType) override {
        
        Order* order = nullptr;

        // 1. Create the specific order type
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

        // 2. Attach Observer
        NotificationService* notifService = new NotificationService();
        order->attach(notifService);

        // 3. Set Standard Properties
        order->setUser(user);
        order->setRestaurant(restaurant);
        order->setItems(menuItems);
        order->setPaymentStrategy(paymentStrategy);
        order->setTotal(totalCost);

        // 4. Set the Future Time
        order->setScheduled(scheduleTime);

        return order;
    }
};

#endif // SCHEDULE_ORDER_FACTORY_H