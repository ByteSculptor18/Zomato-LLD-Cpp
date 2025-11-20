#ifndef DATA_SEEDER_H
#define DATA_SEEDER_H

#include <vector>
#include <string>
#include <iostream>
#include "../Models/Resturant.h" 
#include "../Models/MenuItem.h"
#include "../manager/ResturantManager.h"

using namespace std;

class DataSeeder {
public:
    static void initialize() {
        RestaurantManager* manager = RestaurantManager::getInstance();

        // ============================================================
        //                        DELHI (NCR)
        // ============================================================
        Restaurant* d1 = new Restaurant("Bikaner Sweets", "Delhi", {28.70, 77.10});
        d1->addMenuItem(MenuItem("D01", "Chole Bhature", 140));
        d1->addMenuItem(MenuItem("D02", "Raj Kachori", 110));
        d1->addMenuItem(MenuItem("D03", "Sweet Lassi", 60));
        manager->addRestaurant(d1);

        Restaurant* d2 = new Restaurant("Karim's", "Delhi", {28.65, 77.23});
        d2->addMenuItem(MenuItem("D05", "Mutton Korma", 450));
        d2->addMenuItem(MenuItem("D06", "Chicken Jahangiri", 380));
        d2->addMenuItem(MenuItem("D07", "Sheermal", 40));
        manager->addRestaurant(d2);

        Restaurant* d3 = new Restaurant("The Big Chill Cafe", "Delhi", {28.60, 77.22});
        d3->addMenuItem(MenuItem("D09", "Vodka Penne Pasta", 550));
        d3->addMenuItem(MenuItem("D10", "Mississippi Mud Pie", 320));
        manager->addRestaurant(d3);

        Restaurant* d4 = new Restaurant("Hauz Khas Social", "Delhi", {28.55, 77.19});
        d4->addMenuItem(MenuItem("D13", "LIIT (Cocktail)", 450));
        d4->addMenuItem(MenuItem("D14", "Old Monk + Coke", 200));
        d4->addMenuItem(MenuItem("D16", "Nachos Overload", 310));
        manager->addRestaurant(d4);

        // ============================================================
        //                          MUMBAI
        // ============================================================
        Restaurant* m1 = new Restaurant("Leopold Cafe", "Mumbai", {19.05, 72.82});
        m1->addMenuItem(MenuItem("M01", "Chicken Stroganoff", 450));
        m1->addMenuItem(MenuItem("M02", "Beer Tower", 1200));
        manager->addRestaurant(m1);

        Restaurant* m2 = new Restaurant("Bademiya", "Mumbai", {19.07, 72.87});
        m2->addMenuItem(MenuItem("M05", "Baida Roti", 250));
        m2->addMenuItem(MenuItem("M06", "Mutton Bhuna Roll", 300));
        manager->addRestaurant(m2);

        Restaurant* m3 = new Restaurant("Prithvi Cafe", "Mumbai", {19.10, 72.82});
        m3->addMenuItem(MenuItem("M08", "Irish Coffee", 160));
        m3->addMenuItem(MenuItem("M10", "Cutting Chai", 40));
        manager->addRestaurant(m3);

        Restaurant* m4 = new Restaurant("Joey's Pizza", "Mumbai", {19.12, 72.84});
        m4->addMenuItem(MenuItem("M16", "Chicken Tornado Pizza", 600));
        m4->addMenuItem(MenuItem("M17", "Meat Feast Pizza", 650));
        manager->addRestaurant(m4);

        // ============================================================
        //                         BANGALORE
        // ============================================================
        Restaurant* b1 = new Restaurant("Truffles", "Bangalore", {12.97, 77.59});
        b1->addMenuItem(MenuItem("B01", "All American Burger", 220));
        b1->addMenuItem(MenuItem("B02", "Ferrero Rocher Shake", 190));
        manager->addRestaurant(b1);

        Restaurant* b2 = new Restaurant("Toit", "Bangalore", {12.97, 77.64});
        b2->addMenuItem(MenuItem("B04", "Basmati Blonde (Beer)", 250));
        b2->addMenuItem(MenuItem("B05", "Wood Fire Pizza", 450));
        manager->addRestaurant(b2);

        Restaurant* b3 = new Restaurant("MTR", "Bangalore", {12.95, 77.60});
        b3->addMenuItem(MenuItem("B07", "Rava Idli", 80));
        b3->addMenuItem(MenuItem("B09", "Filter Coffee", 40));
        manager->addRestaurant(b3);

        Restaurant* b4 = new Restaurant("Corner House", "Bangalore", {12.93, 77.62});
        b4->addMenuItem(MenuItem("B14", "Death By Chocolate (DBC)", 250));
        b4->addMenuItem(MenuItem("B15", "Hot Chocolate Fudge", 180));
        manager->addRestaurant(b4);

        // ============================================================
        //                          KOLKATA
        // ============================================================
        Restaurant* k1 = new Restaurant("Peter Cat", "Kolkata", {22.55, 88.35});
        k1->addMenuItem(MenuItem("K01", "Chelo Kebab", 450));
        k1->addMenuItem(MenuItem("K02", "Prawn Cocktail", 300));
        manager->addRestaurant(k1);

        Restaurant* k2 = new Restaurant("Arsalan", "Kolkata", {22.54, 88.36});
        k2->addMenuItem(MenuItem("K04", "Kolkata Mutton Biryani", 350));
        k2->addMenuItem(MenuItem("K05", "Chicken Chaap", 220));
        manager->addRestaurant(k2);

        Restaurant* k3 = new Restaurant("Flurys", "Kolkata", {22.55, 88.35});
        k3->addMenuItem(MenuItem("K07", "English Breakfast", 550));
        k3->addMenuItem(MenuItem("K08", "Rum Ball", 120));
        manager->addRestaurant(k3);

        // ============================================================
        //                         HYDERABAD
        // ============================================================
        Restaurant* h1 = new Restaurant("Paradise Biryani", "Hyderabad", {17.44, 78.48});
        h1->addMenuItem(MenuItem("H01", "Hyderabadi Dum Biryani", 350));
        h1->addMenuItem(MenuItem("H02", "Double Ka Meetha", 120));
        h1->addMenuItem(MenuItem("H03", "Reshmi Kebab", 280));
        manager->addRestaurant(h1);

        Restaurant* h2 = new Restaurant("Chutneys", "Hyderabad", {17.42, 78.45});
        h2->addMenuItem(MenuItem("H04", "Guntur Idli", 140));
        h2->addMenuItem(MenuItem("H05", "Babai Hotel Dosa", 160));
        h2->addMenuItem(MenuItem("H06", "Filter Coffee", 50));
        manager->addRestaurant(h2);

        Restaurant* h3 = new Restaurant("Bawarchi", "Hyderabad", {17.40, 78.49});
        h3->addMenuItem(MenuItem("H07", "Chicken Biryani", 280));
        h3->addMenuItem(MenuItem("H08", "Grilled Chicken", 320));
        manager->addRestaurant(h3);

        // ============================================================
        //                          PUNE
        // ============================================================
        Restaurant* p1 = new Restaurant("German Bakery", "Pune", {18.53, 73.88});
        p1->addMenuItem(MenuItem("P01", "Red Velvet Cake", 220));
        p1->addMenuItem(MenuItem("P02", "Keema Pav", 180));
        p1->addMenuItem(MenuItem("P03", "Iced Tea", 110));
        manager->addRestaurant(p1);

        Restaurant* p2 = new Restaurant("Vaishali", "Pune", {18.51, 73.84});
        p2->addMenuItem(MenuItem("P04", "SPDP (Sev Puri Dahi Puri)", 100));
        p2->addMenuItem(MenuItem("P05", "Mysore Dosa", 140));
        manager->addRestaurant(p2);

        Restaurant* p3 = new Restaurant("Kayani Bakery", "Pune", {18.50, 73.87});
        p3->addMenuItem(MenuItem("P06", "Shrewsbury Biscuits (Pack)", 250));
        p3->addMenuItem(MenuItem("P07", "Mawa Cake", 150));
        manager->addRestaurant(p3);

        // ============================================================
        //                           CHENNAI
        // ============================================================
        Restaurant* c1 = new Restaurant("Saravana Bhavan", "Chennai", {13.08, 80.27});
        c1->addMenuItem(MenuItem("C01", "Mini Tiffin", 180));
        c1->addMenuItem(MenuItem("C02", "Rava Kesari", 80));
        c1->addMenuItem(MenuItem("C03", "Pongal", 90));
        manager->addRestaurant(c1);

        Restaurant* c2 = new Restaurant("Murugan Idli Shop", "Chennai", {13.04, 80.23});
        c2->addMenuItem(MenuItem("C04", "Jigarthanda", 100));
        c2->addMenuItem(MenuItem("C05", "Podi Idli", 90));
        c2->addMenuItem(MenuItem("C06", "Onion Uttapam", 110));
        manager->addRestaurant(c2);

        // ============================================================
        //                            GOA
        // ============================================================
        Restaurant* g1 = new Restaurant("Britto's", "Goa", {15.55, 73.75});
        g1->addMenuItem(MenuItem("G01", "Pork Vindaloo", 450));
        g1->addMenuItem(MenuItem("G02", "Goan Fish Curry", 380));
        g1->addMenuItem(MenuItem("G03", "Bebinca", 150));
        manager->addRestaurant(g1);

        Restaurant* g2 = new Restaurant("Thalassa", "Goa", {15.60, 73.74});
        g2->addMenuItem(MenuItem("G04", "Greek Salad", 350));
        g2->addMenuItem(MenuItem("G05", "Chicken Souvlaki", 480));
        g2->addMenuItem(MenuItem("G06", "Cocktail Pitcher", 1500));
        manager->addRestaurant(g2);

        cout << "✅ [System] Data Seeder: Loaded 30+ Venues across 8 Cities." << endl;
    }
};

#endif // DATA_SEEDER_H