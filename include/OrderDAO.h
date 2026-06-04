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

        Order* getOrder(int orderID);

        vector <Order*> getOrdersByRestaurant(int restID);
        vector <Order*> getOrdersByCustomer(int customerID);

        bool deleteOrder(int orderID);
        bool updateOrderStatus(int ID, string& s);
        bool saveOrderItem(int orderID, int itemID, int count, double price);

        vector <pair<int, int>> getOrderItems(int orderID);
};

#endif