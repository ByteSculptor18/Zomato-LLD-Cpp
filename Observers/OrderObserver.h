#ifndef ORDER_OBSERVER_H
#define ORDER_OBSERVER_H

class Order; // Forward declaration to avoid circular dependency

// Enum to track the state of the Order
enum class OrderStatus {
    PLACED,
    PAID,
    ACCEPTED,
    PREPARING,
    READY,
    OUT_FOR_DELIVERY,
    DELIVERED
};

class OrderObserver {
public:
    virtual ~OrderObserver() {}
    // pure virtual function that concrete observers must implement
    virtual void update(Order* order) = 0; 
};

#endif