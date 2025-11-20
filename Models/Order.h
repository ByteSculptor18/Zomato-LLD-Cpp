#ifndef ORDER_H
#define ORDER_H

#include <iostream>
#include <string>
#include <vector>
#include <algorithm> 
#include "User.h"
#include "Resturant.h" 
#include "MenuItem.h"
#include "../Strategy/PaymentStrategy.h"
#include "../Utils/TimeUtils.h"
#include "../Observers/OrderObserver.h"

using namespace std;

class Order {
protected:
    static int nextOrderId; 
    int orderId;
    User* user;
    Restaurant* restaurant;
    vector<MenuItem> items;
    PaymentStrategy* paymentStrategy;
    double total;
    string scheduled;
    
    // [NEW] Store Agent Name
    string agentName; 

    OrderStatus status;
    vector<OrderObserver*> observers; 

public:
    Order() {
        user = nullptr;
        restaurant = nullptr;
        paymentStrategy = nullptr;
        total = 0.0;
        scheduled = "";
        agentName = "Not Assigned"; // Default
        orderId = ++nextOrderId;
        status = OrderStatus::PLACED;
    }

    virtual ~Order() {
        if(paymentStrategy) delete paymentStrategy;
    }

    // --- Observer Methods ---
    void attach(OrderObserver* observer) { observers.push_back(observer); }
    void detach(OrderObserver* observer) { /* implementation */ }
    
    void notifyObservers() {
        for (OrderObserver* observer : observers) {
            observer->update(this);
        }
    }

    void setStatus(OrderStatus newStatus) {
        this->status = newStatus;
        notifyObservers(); 
    }

    OrderStatus getStatus() const { return status; }

    // --- [NEW] Agent Name Methods ---
    void setAgentName(string name) { agentName = name; }
    string getAgentName() const { return agentName; }

    // --- Existing Methods ---
    bool processPayment() {
        if (paymentStrategy) {
            paymentStrategy->pay(total);
            setStatus(OrderStatus::PAID); 
            return true;
        } else {
            cout << "Please choose a payment mode first" << endl;
            return false;
        }
    }

    virtual string getType() const = 0;

    int getOrderId() const { return orderId; }
    void setUser(User* u) { user = u; }
    User* getUser() const { return user; }
    void setRestaurant(Restaurant* r) { restaurant = r; }
    Restaurant* getRestaurant() const { return restaurant; }
    
    void setItems(const vector<MenuItem>& its) {
        items = its;
        total = 0;
        for (auto &i : items) total += i.getPrice();
    }
    const vector<MenuItem>& getItems() const { return items; }
    
    void setPaymentStrategy(PaymentStrategy* p) { paymentStrategy = p; }
    void setScheduled(const string& s) { scheduled = s; }
    string getScheduled() const { return scheduled; }
    double getTotal() const { return total; }
    void setTotal(double total) { this->total = total; }
};

inline int Order::nextOrderId = 0; 

#endif // ORDER_H