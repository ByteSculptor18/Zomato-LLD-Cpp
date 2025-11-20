#ifndef TRIP_ASSIGNMENT_SERVICE_H
#define TRIP_ASSIGNMENT_SERVICE_H

#include <vector>
#include <cmath>
#include <limits>
#include <iostream>
#include "../Models/DeliveryAgent.h"
#include "../Models/Order.h"
#include "../Models/Resturant.h" // Ensure spelling matches your file name

using namespace std;

class TripAssignmentService {
private:
    vector<DeliveryAgent*> agents;

    // Euclidean Distance Calculation (Simulates GPS)
    double calculateDistance(pair<double, double> loc1, pair<double, double> loc2) {
        return sqrt(pow(loc1.first - loc2.first, 2) + pow(loc1.second - loc2.second, 2));
    }

public:
    TripAssignmentService() {
        // ==================== NORTH INDIA ====================
        // DELHI (Lat: 28.7, Lon: 77.1)
        agents.push_back(new DeliveryAgent("DEL01", "Ramesh Gupta", {28.70, 77.10}));
        agents.push_back(new DeliveryAgent("DEL02", "Suresh Kumar", {28.65, 77.23}));
        agents.push_back(new DeliveryAgent("DEL03", "Vikram Singh", {28.55, 77.20}));
        agents.push_back(new DeliveryAgent("DEL04", "Amit Malhotra", {28.72, 77.12}));

        // ==================== WEST INDIA ====================
        // MUMBAI (Lat: 19.0, Lon: 72.8)
        agents.push_back(new DeliveryAgent("MUM01", "Sachin Tendulkar", {19.07, 72.87}));
        agents.push_back(new DeliveryAgent("MUM02", "Rohit Sharma", {19.05, 72.82}));
        agents.push_back(new DeliveryAgent("MUM03", "Ajay Devgan", {19.10, 72.85}));

        // PUNE (Lat: 18.5, Lon: 73.8)
        agents.push_back(new DeliveryAgent("PUN01", "Radhika Apte", {18.53, 73.88}));
        agents.push_back(new DeliveryAgent("PUN02", "Shreyas Talpade", {18.51, 73.84}));

        // GOA (Lat: 15.5, Lon: 73.7)
        agents.push_back(new DeliveryAgent("GOA01", "Remo D'Souza", {15.55, 73.75}));
        agents.push_back(new DeliveryAgent("GOA02", "Goa Rider", {15.60, 73.74}));

        // ==================== SOUTH INDIA ====================
        // BANGALORE (Lat: 12.9, Lon: 77.5)
        agents.push_back(new DeliveryAgent("BLR01", "Rahul Dravid", {12.97, 77.59}));
        agents.push_back(new DeliveryAgent("BLR02", "Anil Kumble", {12.95, 77.60}));

        // HYDERABAD (Lat: 17.4, Lon: 78.4)
        agents.push_back(new DeliveryAgent("HYD01", "Mirza Ali", {17.44, 78.48}));
        agents.push_back(new DeliveryAgent("HYD02", "Vijay Devarakonda", {17.42, 78.45}));

        // CHENNAI (Lat: 13.0, Lon: 80.2)
        agents.push_back(new DeliveryAgent("CHN01", "Rajinikanth", {13.08, 80.27}));
        agents.push_back(new DeliveryAgent("CHN02", "Dhanush", {13.04, 80.23}));

        // ==================== EAST INDIA ====================
        // KOLKATA (Lat: 22.5, Lon: 88.3)
        agents.push_back(new DeliveryAgent("KOL01", "Sourav Ganguly", {22.57, 88.36}));
        agents.push_back(new DeliveryAgent("KOL02", "Mithun Chakraborty", {22.55, 88.34}));
    }

    ~TripAssignmentService() {
        for (auto agent : agents) delete agent;
    }

    void assignTrip(Order* order) {
        if (order->getStatus() != OrderStatus::PAID) return;

        cout << "\n[System] Searching for nearby Delivery Agents..." << endl;

        // 1. Get Restaurant Coordinates (Default to Delhi if missing)
        pair<double, double> restLoc = {28.70, 77.10}; 
        if (order->getRestaurant()) {
            restLoc = order->getRestaurant()->getGpsLocation();
        }

        // 2. Algorithm: Find Nearest Available Neighbor
        DeliveryAgent* bestAgent = nullptr;
        double minDistance = numeric_limits<double>::max();

        for (auto agent : agents) {
            if (agent->getStatus() == AgentStatus::AVAILABLE) {
                double dist = calculateDistance(restLoc, agent->getLocation());
                
                // Geofencing: Only consider agents within 0.5 degrees (~55km)
                // This prevents a Delhi order from grabbing a Mumbai agent
                if (dist < 0.5 && dist < minDistance) {
                    minDistance = dist;
                    bestAgent = agent;
                }
            }
        }

        // 3. Assignment Logic
        if (bestAgent != nullptr) {
            bestAgent->setStatus(AgentStatus::BUSY);
            
            // ✅ CRITICAL FIX: Save the Agent's Name to the Order
            // This allows NotificationService to print "Sachin picked up your order"
            order->setAgentName(bestAgent->getName());

            cout << "   [OK] Delivery Partner Assigned: " << bestAgent->getName() << endl;
            cout << "   ID: " << bestAgent->getId() << " | Distance: " << (minDistance * 100) << " km away" << endl;
            
            // This triggers the Notification Service (Observer)
            order->setStatus(OrderStatus::OUT_FOR_DELIVERY);
        } else {
            cout << "   [X] No nearby agents found! Order delayed." << endl;
        }
    }
};

#endif // TRIP_ASSIGNMENT_SERVICE_H