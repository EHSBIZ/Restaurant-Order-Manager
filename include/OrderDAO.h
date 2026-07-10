#ifndef ORDER_DAO_H
#define ORDER_DAO_H
#include <bits/stdc++.h>

#include "DatabaseConnection.h"
#include "Order.h"

class OrderDAO {
    private:
        DatabaseConnection& connect;

    public:
        OrderDAO(DatabaseConnection& cn);

        int saveOrder(Order* order);

        Order* getOrder(int orderID) const;

        vector <Order*> getOrdersByRestaurant(int restID) const;
        vector <Order*> getOrdersByCustomer(int customerID) const;

        bool deleteOrder(int orderID);
        bool updateOrderStatus(int ID, string& s);
        bool saveOrderItem(int orderID, int itemID, int count, double price);

        vector <pair<int, int>> getOrderItems(int orderID) const;
        bool getOrderPointsInfo(int orderID, int& customerID, int& earnedPoints) const;
        bool hasNightOrder(int customerID) const;

        int getDaysSinceLastOrder(int customerID) const;
};

#endif