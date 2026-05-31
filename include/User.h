#include <bits/stdc++.h>
#ifndef USER_H
#define USER_H
using namespace std;
#include "Item.h"
#include "Order.h"
#include "RestaurantDAO.h"
#include "DatabaseConnection.h"


class User {
    private:
        string name;
        
    public:
        User(string n);
        virtual ~User() {};
        string getName();
};

class Customer : public User {
    private:
        vector <Item*> shoppingCart;
        vector <Order*> orderHistory;

    public:
        Customer(string n);
        ~Customer();

        void addToSC(Item* item);
        void removeFromSC(int ItemID);
        void showSC();
        void clearSC();
        
        void finalizeOrder(Restaurant* r);
        void getOrderHistory();

};

class Manager : public User {
    private:
        Restaurant* myRest;

    public:
        Manager(string n, Restaurant* r);
        void editRestaurantInfo(string i);
        void addToRestMenu(Item* item);
        void remFromRestMenu(int itemID);
        void getOrders();
        void updateOrder(int OrderID, string s);

        Restaurant* getRestaurant() const;
};

class SystemAdmin : public User {
    private:
        DatabaseConnection* connect;
        RestaurantDAO* restDAO;

    public:
        SystemAdmin(string n, DatabaseConnection* cn);
        ~SystemAdmin();
        void addRestaurant();
        void changeRestStatus(int ID, bool s);
        void report();

        // مشاهده گزارش های کلی شامل آمار فروش، تعداد سفارش ها و میزان فعالیت کاربران
};

#endif