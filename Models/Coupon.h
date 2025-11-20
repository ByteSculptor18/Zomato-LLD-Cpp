#ifndef COUPON_H
#define COUPON_H

#include <string>
using namespace std;

// Defines if the discount is a flat amount (e.g., ₹50 off) or a percentage (e.g., 10% off)
enum class DiscountType { 
    PERCENTAGE, 
    FIXED_AMOUNT 
};

class Coupon {
private:
    string code;
    DiscountType type;
    double value;          // Amount (e.g., 50.0) or Percentage (e.g., 10.0)
    double minOrderValue;  // Minimum cart value required to use this coupon

public:
    Coupon(string c, DiscountType t, double v, double minV) 
        : code(c), type(t), value(v), minOrderValue(minV) {}

    // Getters
    string getCode() const { return code; }
    DiscountType getType() const { return type; }
    double getValue() const { return value; }
    double getMinOrderValue() const { return minOrderValue; }
};

#endif // COUPON_H