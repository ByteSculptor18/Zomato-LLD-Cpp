#ifndef CART_SERVICE_H
#define CART_SERVICE_H

#include <iostream>
#include <string>
#include <vector>
#include <map>
#include "../Models/Cart.h"
#include "../Models/Coupon.h"

using namespace std;

class CartService {
public:
    // Helper function: specific to this service
    // In a real system, this would query a Database (SQL/Mongo)
    Coupon* getCouponByCode(const string& code) {
        // --- MOCK DATABASE ---
        if (code == "FLAT50") {
            return new Coupon("FLAT50", DiscountType::FIXED_AMOUNT, 50.0, 150.0); // ₹50 off on ₹150+
        }
        else if (code == "ZOMATO20") {
            return new Coupon("ZOMATO20", DiscountType::PERCENTAGE, 20.0, 500.0); // 20% off on ₹500+
        }
        else if (code == "WELCOME100") {
            return new Coupon("WELCOME100", DiscountType::FIXED_AMOUNT, 100.0, 300.0); // ₹100 off on ₹300+
        }
        return nullptr; // Coupon not found
    }

    // The Core Feature Logic
    void applyCoupon(Cart* cart, const string& code) {
        if (cart->isEmpty()) {
            cout << "⚠️ Cart is empty! Add items before applying a coupon." << endl;
            return;
        }

        Coupon* coupon = getCouponByCode(code);

        // 1. Validate Coupon Existence
        if (coupon == nullptr) {
            cout << "❌ Invalid Coupon Code: " << code << endl;
            return;
        }

        double currentTotal = cart->getTotalCost();

        // 2. Validate Minimum Order Value
        if (currentTotal < coupon->getMinOrderValue()) {
            cout << "❌ Coupon '" << code << "' not applicable." << endl;
            cout << "   Required minimum order value: ₹" << coupon->getMinOrderValue() << endl;
            cout << "   Your Cart: ₹" << currentTotal << endl;
            delete coupon; // Cleanup
            return;
        }

        // 3. Calculate Discount
        double discountAmount = 0.0;
        if (coupon->getType() == DiscountType::FIXED_AMOUNT) {
            discountAmount = coupon->getValue();
        } else {
            // Percentage calculation
            discountAmount = currentTotal * (coupon->getValue() / 100.0);
        }

        // Safety Check: Discount cannot exceed total bill
        if (discountAmount > currentTotal) {
            discountAmount = currentTotal;
        }

        // 4. Update Cart Total
        double newTotal = currentTotal - discountAmount;
        cart->setTotalCost(newTotal); // Ensure your Cart.h has this setter!

        // 5. Success Message
        // Inside applyCoupon...
        cout << "------------------------------------" << endl;
        cout << "   [OK] Coupon '" << code << "' Applied Successfully!" << endl;
        cout << "   Original Total: Rs. " << currentTotal << endl;
        cout << "   Discount:       -Rs. " << discountAmount << endl;
        cout << "   New Total:      Rs. " << newTotal << endl;
        cout << "------------------------------------" << endl;

        delete coupon; // Cleanup
    }
};

#endif // CART_SERVICE_H