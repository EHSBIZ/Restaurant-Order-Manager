#ifndef RESTAURANT_H
#define RESTAURANT_H
#include <bits/stdc++.h>
using namespace std;
#include "Item.h"

class Order;

class Restaurant {
    private:
        int restaurantID;
        string restaurantName;
        string restaurantAddress;
        bool restaurantStatus;
        int preparationTime;
        string restaurantPhoneNumber;
        string restaurantInfo;
        vector <Item*> menu;
        vector <Order*> orders;
        
    public:
        Restaurant(int id, string n, string ad, bool st, int pt, string pn, string inf);
        ~Restaurant();

        bool getStatus() const;
        int getID() const;
        int getPrepTime() const;

        string getName() const;
        string getAddress() const;
        string getPhoneNumber() const;
        string getInfo() const;

        void setName(string n);
        void setAddress(string a);
        void setStatus(bool s);
        void setInfo(string i);
        void setPrepTime(int pt);
        void setPhoneNumber(string pn);

        const vector <Item*>& getMenu() const;
        void displayMenu() const;
        void addMenuItem(Item* item);
        void remMenuItem(int itemID);

        void addOrder(Order* o);
        const vector <Order*>& getOrders() const;
        void setOrderStatus(int oid, string s);
};

#endif