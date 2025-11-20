#ifndef CART_H
#define CART_H

#include <vector>
#include <iostream>
#include "MenuItem.h"
#include "Resturant.h" // Ensure this matches your spelling (Restaurant vs Resturant)

using namespace std;

class Cart {
private:
    Restaurant* restaurant;
    vector<MenuItem> items;
    double totalCost; // ✅ Stored variable for the cost

public:
    Cart() {
        restaurant = nullptr;
        totalCost = 0.0;
    }

    Restaurant* getRestaurant() const { return restaurant; }
    
    void setRestaurant(Restaurant* r) {
        // If changing restaurant, ideally clear the old items
        if (restaurant != r) {
            restaurant = r;
            items.clear();
            totalCost = 0.0;
        }
    }

    void addItem(MenuItem item) {
        items.push_back(item);
        // ✅ Logic: Add price to totalCost immediately
        totalCost += item.getPrice();
    }

    const vector<MenuItem>& getItems() const {
        return items;
    }

    bool isEmpty() const {
        return items.empty();
    }

    void clear() {
        items.clear();
        totalCost = 0.0;
        // Note: We usually keep the restaurant selected, or set to nullptr depending on logic
    }

    // --- CRITICAL FIXES FOR YOUR ERROR ---

    // 1. Getter returns the stored variable
    double getTotalCost() const {
        return totalCost;
    }

    // 2. ✅ The Setter required by CartService::applyCoupon
    void setTotalCost(double cost) {
        this->totalCost = cost;
    }
};

#endif // CART_H