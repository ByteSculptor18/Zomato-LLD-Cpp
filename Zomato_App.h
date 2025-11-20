#ifndef ZOMATO_APP_H
#define ZOMATO_APP_H

#include <vector>
#include <string>
#include <iostream>

// Core System Headers
#include "Models/User.h"
#include "Models/Resturant.h" 
#include "Models/Cart.h"
#include "manager/ResturantManager.h"
#include "manager/OrderManager.h"
#include "Strategy/PaymentStrategy.h"
#include "Factories/NowOrderFactory.h"
#include "Factories/ScheduleOrderFactory.h"
#include "Services/CartService.h"
#include "Utils/DataSeeder.h" 

using namespace std;

class TomatoApp {
public:
    TomatoApp() {
        // ✅ Initialize all 30+ restaurants & cities automatically
        DataSeeder::initialize(); 
    }

    // --- 1. Search Logic ---
    vector<Restaurant*> searchRestaurants(const string& location) {
        return RestaurantManager::getInstance()->searchByLocation(location);
    }

    // --- 2. Selection Logic ---
    void selectRestaurant(User* user, Restaurant* restaurant) {
        // If switching restaurants, this resets the cart automatically in Cart logic
        user->getCart()->setRestaurant(restaurant);
    }

    // --- 3. Add to Cart ---
    void addToCart(User* user, const string& itemCode) {
        Restaurant* restaurant = user->getCart()->getRestaurant();
        
        if (!restaurant) {
            cout << "Error: Please select a restaurant (Option 1) first." << endl;
            return;
        }

        // Find the item in the restaurant's menu
        bool found = false;
        for (const auto& item : restaurant->getMenu()) {
            if (item.getCode() == itemCode) {
                user->getCart()->addItem(item);
                cout << "Added: " << item.getName() << " to cart." << endl;
                found = true;
                break;
            }
        }

        if (!found) {
            cout << "Item Code '" << itemCode << "' not found in " << restaurant->getName() << endl;
        }
    }

    // --- 4. Coupon Logic ---
    void applyCoupon(User* user, string code) {
        CartService service; 
        service.applyCoupon(user->getCart(), code);
    }

    // --- 5. Checkout Logic ---
    Order* checkoutNow(User* user, const string& orderType, PaymentStrategy* paymentStrategy) {
        return checkout(user, orderType, paymentStrategy, new NowOrderFactory());
    }

    Order* checkoutScheduled(User* user, const string& orderType, PaymentStrategy* paymentStrategy, const string& scheduleTime) {
        return checkout(user, orderType, paymentStrategy, new ScheduleOrderFactory(scheduleTime));
    }

    // Internal helper for checkout
    Order* checkout(User* user, const string& orderType, 
                    PaymentStrategy* paymentStrategy, OrderFactory* orderFactory) {
        
        if (user->getCart()->isEmpty()) {
            cout << "Cart is empty! Add items first." << endl;
            delete orderFactory;
            return nullptr;
        }

        Cart* userCart = user->getCart();
        Restaurant* orderedRestaurant = userCart->getRestaurant();
        vector<MenuItem> itemsOrdered = userCart->getItems();
        double totalCost = userCart->getTotalCost(); 

        // Create Order (Observer attached inside Factory)
        Order* order = orderFactory->createOrder(user, userCart, orderedRestaurant, itemsOrdered, paymentStrategy, totalCost, orderType);
        
        // Add to global history
        OrderManager::getInstance()->addOrder(order);
        
        delete orderFactory; // Clean up factory memory
        return order;
    }

    // --- 6. Payment Processing ---
    void payForOrder(User* user, Order* order) {
        // processPayment() returns true if successful and sets status to PAID
        // Setting status to PAID automatically triggers the NotificationService (Observer)
        bool isPaymentSuccess = order->processPayment();

        if(isPaymentSuccess) {
            user->getCart()->clear(); // Clear the cart after success
        }  
    }

    // --- 7. Rating System [NEW] ---
    void rateRestaurant(Order* order, int rating) {
        if (order && order->getRestaurant()) {
            order->getRestaurant()->addRating(rating);
            cout << "   Thank you! You rated " << order->getRestaurant()->getName() 
                 << " " << rating << " stars." << endl;
            cout << "   New Average Rating: " << order->getRestaurant()->getRating() << "/5.0" << endl;
        }
    }

    // --- 8. Display Helper ---
    void printUserCart(User* user) {
        Cart* c = user->getCart();
        if(c->isEmpty()) {
            cout << "\n[Cart is Empty]" << endl;
            return;
        }
        cout << "\n--- YOUR CART ---" << endl;
        Restaurant* r = c->getRestaurant();
        if(r) cout << "Restaurant: " << r->getName() << endl;
        
        for (const auto& item : c->getItems()) {
            cout << item.getName() << " \t: Rs. " << item.getPrice() << endl;
        }
        cout << "-----------------" << endl;
        cout << "Total Pay : Rs. " << c->getTotalCost() << endl;
        cout << "-----------------" << endl;
    }
};

#endif // ZOMATO_APP_H