#include "../include/RestaurantDAO.h"
#include <sqlite3.h>

RestaurantDAO::RestaurantDAO(DatabaseConnection &cn) : connect(cn) {}

bool RestaurantDAO::addRestaurant(const Restaurant &rest) {
    string sql = "INSERT INTO restaurants (name, address, status, prep_time, phone, info) "
                 "VALUES ('" +
                 rest.getName() + "', '" + rest.getAddress() + "', " +
                 to_string(rest.getStatus()) + ", " + to_string(rest.getPrepTime()) +
                 ", '" + rest.getPhoneNumber() + "', '" + rest.getInfo() + "');";

    return connect.execute(sql);
}

vector<Restaurant *> RestaurantDAO::getAllRestaurants() const {
    vector<Restaurant *> rests;

    string sql = "SELECT * FROM restaurants;";

    sqlite3_stmt *stmt;
    sqlite3_prepare_v2(connect.getDatabase(), sql.c_str(), -1, &stmt, nullptr);

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        int id = sqlite3_column_int(stmt, 0);
        string name = (const char *)sqlite3_column_text(stmt, 1);
        string address = (const char *)sqlite3_column_text(stmt, 2);
        bool status = sqlite3_column_int(stmt, 3);
        int prepTime = sqlite3_column_int(stmt, 4);
        string phone = (const char *)sqlite3_column_text(stmt, 5);
        string info = (const char *)sqlite3_column_text(stmt, 6);

        rests.push_back(new Restaurant(id, name, address, status, prepTime, phone, info));
    }

    sqlite3_finalize(stmt);
    return rests;
}

Restaurant *RestaurantDAO::getRestaurant(int ID) const {
    string sql = "SELECT* FROM restaurants WHERE id = " + to_string(ID) + ";";

    sqlite3_stmt *stmt;

    sqlite3_prepare_v2(connect.getDatabase(), sql.c_str(), -1, &stmt, nullptr);

    if (sqlite3_step(stmt) == SQLITE_ROW) {
        string name = (const char *)sqlite3_column_text(stmt, 1);
        string address = (const char *)sqlite3_column_text(stmt, 2);
        bool status = sqlite3_column_int(stmt, 3);
        int prepTime = sqlite3_column_int(stmt, 4);
        string phone = (const char *)sqlite3_column_text(stmt, 5);
        string info = (const char *)sqlite3_column_text(stmt, 6);

        sqlite3_finalize(stmt);

        return new Restaurant(ID, name, address, status, prepTime, phone, info);
    }

    sqlite3_finalize(stmt);
    return nullptr;
}

bool RestaurantDAO::changeRestaurantStatus(int ID, bool status) {
    string sql = "UPDATE restaurants SET status = " + to_string(status) +
                 " WHERE id = " + to_string(ID) + ";";

    return connect.execute(sql);
}

bool RestaurantDAO::updateRestaurant(const Restaurant &rest) {
    string sql = "UPDATE restaurants SET name = '" + rest.getName() +
                 "', address = '" + rest.getAddress() +
                 "', prep_time = " + to_string(rest.getPrepTime()) +
                 ", phone = '" + rest.getPhoneNumber() +
                 "', info = '" + rest.getInfo() +
                 "' WHERE id = " + to_string(rest.getID()) + ";";

    return connect.execute(sql);
}

bool RestaurantDAO::deleteRestaurant(int ID) {
    string sql = "DELETE FROM restaurants WHERE id = " + to_string(ID) + ";";
    return connect.execute(sql);
}

double RestaurantDAO::getTotalSales() const {
    double total = 0;
    string sql = "SELECT SUM(total_price) as total FROM orders WHERE status = 'delivered';";

    sqlite3_stmt *stmt;
    sqlite3_prepare_v2(connect.getDatabase(), sql.c_str(), -1, &stmt, nullptr);

    if (sqlite3_step(stmt) == SQLITE_ROW)
        total = sqlite3_column_double(stmt, 0);

    sqlite3_finalize(stmt);
    return total;
}

int RestaurantDAO::getTotalOrders() const {
    int count = 0;
    string sql = "SELECT COUNT(*) as cnt FROM orders;";

    sqlite3_stmt *stmt;

    sqlite3_prepare_v2(connect.getDatabase(), sql.c_str(), -1, &stmt, nullptr);

    if (sqlite3_step(stmt) == SQLITE_ROW)
        count = sqlite3_column_int(stmt, 0);

    sqlite3_finalize(stmt);

    return count;
}

map<string, int> RestaurantDAO::getUserActivity() const {
    map<string, int> activity;

    string sql = "SELECT u.name, COUNT(o.id) as order_count "
                 "FROM users u "
                 "LEFT JOIN orders o ON u.id = o.customer_id "
                 "WHERE u.role = 'customer' "
                 "GROUP BY u.id "
                 "ORDER BY order_count DESC;";

    sqlite3_stmt *stmt;
    sqlite3_prepare_v2(connect.getDatabase(), sql.c_str(), -1, &stmt, nullptr);

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        string name = (const char *)sqlite3_column_text(stmt, 0);
        int orderCount = sqlite3_column_int(stmt, 1);
        activity[name] = orderCount;
    }

    sqlite3_finalize(stmt);
    return activity;
}