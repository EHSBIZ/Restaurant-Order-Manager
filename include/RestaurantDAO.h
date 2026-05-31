#include <bits/stdc++.h>
#ifndef RESTAURANTDAO_H
#define RESTAURANTDAO_H

#include "DatabaseConnection.h"
#include "Restaurant.h"

class RestaurantDAO {
    private:
        DatabaseConnection& connect;

    public:
        RestaurantDAO(DatabaseConnection& cn);
        bool addRestaurant(const Restaurant& rest);
        vector <Restaurant*> getAllRestaurants();

        Restaurant* getRestaurant(int ID);

        bool changeRestaurantStatus(int ID, bool status);
        bool updateRestaurant(const Restaurant& rest);
        bool deleteRestaurant(int ID);

        double getTotalSales();
        int getTotalOrders();
        map <string, int> getUserActivity();
};

#endif 