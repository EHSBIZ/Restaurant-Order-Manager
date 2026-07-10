#ifndef USER_H
#define USER_H
#include <bits/stdc++.h>
using namespace std;
#include "Item.h"
#include "Order.h"
#include "membershipLevel.h"
#include "RestaurantDAO.h"
#include "DatabaseConnection.h"

class User {
    private:
        string name;
        int userID;
        
    public:
        User(string n, int ID);
        virtual ~User() {};
        string getName() const;
        int getID() const;
};

class Customer : public User {
    private:
        vector <Item*> shoppingCart;
        vector <Order*> orderHistory;
        DatabaseConnection* connect;
        double totalCost = 0;

        int loyaltyPoints = 0;
        MembershipLevel* levelStrategy;
        vector <string> levelHistory;

        vector <string> badges;

    public:
        Customer(string n, int ID, DatabaseConnection* cn);
        ~Customer();

        void addToSC(Item* item);
        void removeFromSC(int ItemID);
        void showSC() const;
        void clearSC();
        double getTotalCost() const;
        
        void finalizeOrder(Restaurant* r);
        void syncOrderHistory();
        void getOrderHistory();

        int getLoyaltyPoints() const;
        int getPointstoNextLevel() const;
        string getCurrentLevel() const;
        void updateLevel();
        void addPoints(int p);
        void setLevel(MembershipLevel* newLevel);
        void showLevelInfo() const;

        void setLoyaltyPoints(int p);
        void setMemberShipLevel(const string& level);

        string getLevelColor() const;

        void updateBadges();
        const vector <string>& getBadges() const;

        void checkAndIssueMonthlyCoupons();
        void showCoupons() const;

        void checkForDowngrade();
};

class Manager : public User {
    private:
        Restaurant* myRest;
        DatabaseConnection* connect;

    public:
        Manager(string n, int ID, Restaurant* r, DatabaseConnection* cn);
        void editRestaurantInfo(int choice);
        void addToRestMenu(Item* item);
        void remFromRestMenu(int itemID);
        void editMenuItem(int itemID, int choice);
        void getOrders() const;
        void updateOrder(int OrderID, string s);

        Restaurant* getRestaurant() const;
};

class SystemAdmin : public User {
    private:
        DatabaseConnection* connect;
        RestaurantDAO* restDAO;

    public:
        SystemAdmin(string n, int ID, DatabaseConnection* cn);
        ~SystemAdmin();
        void addRestaurant(int ID);
        void changeRestStatus(int ID, bool s);
        void report() const;

        void adjustUserPoints(int userID, int newP);
        void showLevelChangeLogs() const;
        void runDowngradeCheck();
};

#endif