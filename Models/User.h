#ifndef USER_H
#define USER_H

#include <string>
#include "Cart.h" // Make sure this path is correct relative to Models folder

using namespace std;

class User {
private:
    string userId;
    string name;
    string address; // Address field
    Cart* cart;     // User has a Cart

public:
    // ✅ FIX: Constructor now accepts 3 arguments (ID, Name, Address)
    User(string id, string n, string addr) 
        : userId(id), name(n), address(addr) {
        cart = new Cart(); // Initialize a new empty cart for the user
    }

    // Destructor to clean up memory
    ~User() {
        if (cart) {
            delete cart;
        }
    }

    // Getters
    string getId() const { return userId; }
    string getName() const { return name; }
    
    // ✅ FIX: Getter for Address (needed for DeliveryOrder)
    string getAddress() const { return address; }
    
    Cart* getCart() const { return cart; }
};

#endif // USER_H