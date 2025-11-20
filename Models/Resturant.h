#ifndef RESTURANT_H // Check spelling matches your file
#define RESTURANT_H

#include <string>
#include <vector>
#include <utility> // For pair
#include "MenuItem.h"

using namespace std;

class Restaurant {
private:
    string name;
    string location; // City Name
    vector<MenuItem> menu;
    pair<double, double> gpsLocation; // Latitude, Longitude
    
    // [NEW] Rating Data
    double totalRating;
    int ratingCount;

public:
    Restaurant(string n, string loc, pair<double, double> gps = {0,0}) 
        : name(n), location(loc), gpsLocation(gps), totalRating(4.0), ratingCount(1) {}

    void addMenuItem(MenuItem item) {
        menu.push_back(item);
    }

    string getName() const { return name; }
    string getLocation() const { return location; }
    pair<double, double> getGpsLocation() const { return gpsLocation; }
    const vector<MenuItem>& getMenu() const { return menu; }

    // [NEW] Rating Logic
    void addRating(int rating) {
        totalRating += rating;
        ratingCount++;
    }

    double getRating() const {
        if (ratingCount == 0) return 0.0;
        return totalRating / ratingCount;
    }
};

#endif // RESTURANT_H