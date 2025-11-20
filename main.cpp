#include <iostream>
#include <string>
#include <limits> 

// Include Core Headers
#include "Zomato_App.h"
#include "Models/User.h"
#include "Services/TripAssignmentService.h"
#include "Factories/PaymentStrategyFactory.h"

using namespace std;

// Helper to clear console input buffer
void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int main() {
    // --- 1. SYSTEM INITIALIZATION ---
    // TomatoApp constructor now calls DataSeeder automatically
    TomatoApp app; 
    TripAssignmentService tripService;
    
    // Create a dummy user (User now accepts address in constructor)
    User* currentUser = new User("U100", "Aditya", "Delhi");
    
    cout << "==========================================" << endl;
    cout << "      ZOMATO CONSOLE APP (FINAL)          " << endl;
    cout << "==========================================" << endl;

    bool running = true;
    while (running) {
        cout << "\n--- MAIN MENU ---" << endl;
        cout << "1. Search & Select Restaurant" << endl;
        cout << "2. [Info] Select by Name" << endl;
        cout << "3. Add Item to Cart" << endl;
        cout << "4. View Cart" << endl;
        cout << "5. Apply Coupon" << endl;
        cout << "6. Checkout & Pay (Full Flow)" << endl;
        cout << "7. Exit" << endl;
        cout << "Enter choice: ";

        int choice;
        if (!(cin >> choice)) { // Input validation
            cout << "Invalid input. Please enter a number." << endl;
            clearInput();
            continue;
        }

        switch (choice) {
        case 1: {
            // --- STEP 1: SEARCH ---
            cout << "Enter City (e.g., Delhi, Mumbai, Bangalore, Kolkata, Pune, Goa): ";
            string loc;
            cin >> loc;
            auto results = app.searchRestaurants(loc);
            
            if (results.empty()) {
                cout << "No restaurants found in " << loc << endl;
            } else {
                cout << "\n--- FOUND " << results.size() << " RESTAURANTS ---" << endl;
                for (size_t i = 0; i < results.size(); ++i) {
                    // Print Name and Rating
                    cout << i + 1 << ". " << results[i]->getName() 
                         << " (" << results[i]->getLocation() << ") "
                         << "[Rating: " << results[i]->getRating() << "*]" << endl;
                }

                // --- STEP 2: SELECT ---
                cout << "\nEnter the number to select (or 0 to cancel): ";
                int selection;
                cin >> selection;

                if (selection > 0 && selection <= results.size()) {
                    Restaurant* selected = results[selection - 1];
                    app.selectRestaurant(currentUser, selected);
                    
                    // --- STEP 3: SHOW MENU ---
                    cout << "\n===================================" << endl;
                    cout << "   WELCOME TO " << selected->getName() << endl;
                    cout << "===================================" << endl;
                    cout << "CODE  | ITEM NAME           | PRICE" << endl;
                    cout << "-----------------------------------" << endl;
                    for(auto& item : selected->getMenu()) {
                        cout << item.getCode() << "   | " << item.getName() << " \t| Rs." << item.getPrice() << endl;
                    }
                    cout << "-----------------------------------" << endl;
                    cout << "Tip: Use Option 3 to add items using the CODE (e.g., D01)" << endl;
                } else {
                    cout << "Selection cancelled." << endl;
                }
            }
            break;
        }
        case 2: {
            cout << "Please use Option 1 to Search, Select, and View Menu easily." << endl;
            break;
        }
        case 3: {
            cout << "Enter Item Code (e.g., D01): ";
            string code;
            cin >> code;
            app.addToCart(currentUser, code);
            break;
        }
        case 4: {
            app.printUserCart(currentUser);
            break;
        }
        case 5: {
            cout << "Enter Coupon Code (Try 'FLAT50', 'ZOMATO20', 'WELCOME100'): ";
            string code;
            cin >> code;
            app.applyCoupon(currentUser, code);
            break;
        }
        case 6: {
            // 1. Payment Type
            cout << "Select Payment Mode (1: UPI, 2: CARD): ";
            int pMode;
            cin >> pMode;
            
            string type = (pMode == 1) ? "UPI" : "CARD";
            string data;
            
            if (pMode == 1) cout << "Enter UPI ID: ";
            else cout << "Enter Card Number: ";
            cin >> data;

            // 2. Factory creates the specific Strategy
            PaymentStrategy* strategy = PaymentStrategyFactory::getPaymentStrategy(type, data);

            // 3. Checkout Process
            Order* order = app.checkoutNow(currentUser, "Delivery", strategy);

            if (order != nullptr) {
                // 4. Process Payment (Triggers Notification Service)
                app.payForOrder(currentUser, order);

                // 5. Assign Delivery Agent (Triggers Trip Service)
                // This will simulate GPS finding the nearest rider
                tripService.assignTrip(order);

                // 6. Delivery Simulation
                cout << "\n... Rider is on the way ..." << endl;
                order->setStatus(OrderStatus::DELIVERED);
                cout << "ding-dong! Your Order has been delivered!" << endl;

                // 7. Rating System
                cout << "\nHow was the food from " << order->getRestaurant()->getName() << "?" << endl;
                cout << "Enter Rating (1-5): ";
                int stars;
                cin >> stars;
                if(stars >= 1 && stars <= 5) {
                    app.rateRestaurant(order, stars);
                } else {
                    cout << "Skipped rating." << endl;
                }
            }
            break;
        }
        case 7:
            running = false;
            cout << "Exiting Application. Thank you!" << endl;
            break;
        default:
            cout << "Invalid Option!" << endl;
            clearInput();
        }
    }

    delete currentUser;
    return 0;
}