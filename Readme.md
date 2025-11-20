# 🍕 Zomato Clone - Low Level Design (LLD)

A C++ console-based food delivery application simulation that demonstrates advanced Object-Oriented Design principles and Design Patterns.

## 🌟 Key Features
* **Search & Discovery:** Search restaurants by City (Delhi, Mumbai, Bangalore, etc.) with partial matching.
* **Cart Management:** Dynamic cart with coupon application logic.
* **Geospatial Logistics:** `TripAssignmentService` uses Euclidean geometry to find the nearest delivery agent to the restaurant (Geofencing).
* **Live Order Tracking:** Simulates order status updates (Placed -> Paid -> Out for Delivery -> Delivered).
* **Rating System:** Users can rate restaurants, updating the live average score.

## 🏗️ Design Patterns Implemented
This project is architected using standard GoF Design Patterns:

1.  **Singleton Pattern:** Used for `RestaurantManager` and `OrderManager` to maintain a single source of truth for data.
2.  **Factory Pattern:** `OrderFactory` (and subclasses) decouples the complex logic of creating different order types (Delivery vs. Pickup).
3.  **Strategy Pattern:** `PaymentStrategy` allows switching between payment algorithms (UPI vs. Credit Card) at runtime without changing the core logic.
4.  **Observer Pattern:** `NotificationService` observes `Order` status changes. When an order is paid or picked up, the customer is automatically notified.

## 🛠️ Tech Stack
* **Language:** C++ (Standard 17/20 recommended)
* **Paradigm:** Object-Oriented Programming (OOP)
* **Interface:** Command Line Interface (CLI)

## 📂 Project Structure
```text
Zomato_Project/
├── main.cpp                   # User Interface Loop
├── Zomato_App.h               # Controller / Facade
├── Services/                  # Business Logic (Trip Assignment, Notifications)
├── Models/                    # Entities (Order, User, Restaurant)
├── Factories/                 # Object Creation
├── Strategies/                # Payment Algorithms
├── Observers/                 # Event Listeners
└── Utils/                     # Helpers & Data Seeding