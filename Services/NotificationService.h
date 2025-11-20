#ifndef NOTIFICATION_SERVICE_H
#define NOTIFICATION_SERVICE_H

#include <iostream>
#include "../Models/Order.h"            
#include "../Observers/OrderObserver.h" 

using namespace std;

class NotificationService : public OrderObserver {
public:
    void update(Order* order) override {
        cout << "--------------------------------------------------" << endl;
        cout << "               NOTIFICATION ALERT                 " << endl;
        cout << "Order ID: " << order->getOrderId() << endl;
        
        OrderStatus status = order->getStatus();
        if (status == OrderStatus::PLACED) {
             cout << "Message: Your order has been placed successfully!" << endl;
        }
        else if (status == OrderStatus::PAID) {
             cout << "Message: Payment received. Restaurant is preparing your food." << endl;
        }
        else if (status == OrderStatus::OUT_FOR_DELIVERY) {
             // ✅ [FIX] Shows the specific Rider Name
             cout << "Message: " << order->getAgentName() << " has picked up your order!" << endl;
             cout << "         They are on the way." << endl;
        }
        else if (status == OrderStatus::DELIVERED) {
             cout << "Message: Order Delivered. Enjoy your meal!" << endl;
        }
        cout << "--------------------------------------------------" << endl;
    }
};

#endif