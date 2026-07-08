#ifndef ORDER_H
#define ORDER_H
#include <bits/stdc++.h>
using namespace std;

class Customer;
class Restaurant;
class Item;

class Order {
    private:
        int orderID;
        double totalCost;
        Customer* customer;
        Restaurant* restaurant;
        vector <Item*> items;
        string status;
        bool ownItems = false;

        double basePrice = 0;
        double discount = 0;
        double shippingCost = 0;
        int earnedPoints = 0;
        string levelAtOrder = "Normal";
        
    public:
        Order(Customer* c, Restaurant* r);
        Order(int id, Customer* c, Restaurant* r, string s);
        ~Order();

        void addItem(Item* item);
        void remItem(int itemID);
        void clearItems();
        
        void setStatus(string s);
        void setOrderID(int i);
        void setOwnItems(bool o);
        
        const vector <Item*>& getItems() const;
        string getStatus() const;
        int getOrderID() const;
        double getTotalCost() const;
        Customer* getCustomer() const;
        Restaurant* getRestaurant() const;
        void display() const;



        void setBasePrice(double p);
        void setDiscount(double d);
        void setShippingCost(double s);
        void setEarnedPoints(int p);
        void setLevelAtOrder(const string& level);
        void setTotalCost(double cost);
        void displayDetailedInvoice() const;

        double getBasePrice() const;
        double getDiscount() const;
        double getShippingCost() const;
        int getEarnedPoints() const;
        string getLevelAtOrder() const;
};


#endif