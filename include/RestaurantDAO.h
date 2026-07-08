#ifndef RESTAURANTDAO_H
#define RESTAURANTDAO_H
#include <bits/stdc++.h>

#include "DatabaseConnection.h"
#include "Restaurant.h"

class RestaurantDAO {
    private:
        DatabaseConnection& connect;

    public:
        RestaurantDAO(DatabaseConnection& cn);
        bool addRestaurant(const Restaurant& rest);
        vector <Restaurant*> getAllRestaurants() const;

        Restaurant* getRestaurant(int ID) const;

        bool changeRestaurantStatus(int ID, bool status);
        bool updateRestaurant(const Restaurant& rest);
        bool deleteRestaurant(int ID);

        double getTotalSales() const;
        int getTotalOrders() const;
        map <string, int> getUserActivity() const;
};

#endif 