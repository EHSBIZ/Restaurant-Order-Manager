#include "../include/DatabaseConnection.h"
#include "../include/Restaurant.h"
#include "../include/OrderDAO.h"
#include "../include/User.h"
#include <sqlite3.h>

OrderDAO::OrderDAO(DatabaseConnection& cn) : connect(cn) {}

int OrderDAO::saveOrder(Order* order) {
    string sql = "INSERT INTO orders (customer_id, restaurant_id, status, total_price) "
                 "VALUES (" + to_string(order->getCustomer()->getID()) + ", " +
                  to_string(order->getRestaurant()->getID()) + ", '" +
                  order->getStatus() + "', " +
                  to_string(order->getTotalCost()) + ");";

    if (!connect.execute(sql)) {
        return -1;
    }

    sql = "SELECT last_insert_rowid();";
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(connect.getDatabase(), sql.c_str(), -1, &stmt, nullptr);

    int lastID = -1;

    if (sqlite3_step(stmt) == SQLITE_ROW)
        lastID = sqlite3_column_int(stmt, 0);

    sqlite3_finalize(stmt);
    return lastID;
}

Order* OrderDAO::getOrder(int orderID) {
    string sql = "SELECT * FROM orders WHERE id = " + to_string(orderID) + ";";

    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(connect.getDatabase(), sql.c_str(), -1, &stmt, nullptr);

    Order* order = nullptr;

    if (sqlite3_step(stmt) == SQLITE_ROW) {
        int ID = sqlite3_column_int(stmt, 0);
        int customerID = sqlite3_column_int(stmt, 1);
        int restaurantID = sqlite3_column_int(stmt, 2);
        string status = (const char*)sqlite3_column_text(stmt, 3);
        string date = (const char*)sqlite3_column_text(stmt, 4);
        double totalCost = sqlite3_column_double(stmt, 5);

        order = new Order(nullptr, nullptr);
        order->setOrderID(ID);
        order->setStatus(status);
    }

    sqlite3_finalize(stmt);
    return order;
}

vector <Order*> OrderDAO::getOrdersByRestaurant(int restID) {
    vector <Order*> orders;
    string sql = "SELECT * FROM orders WHERE restaurant_id = " + to_string(restID) + ";";

    sqlite3_stmt* stmt;

    sqlite3_prepare_v2(connect.getDatabase(), sql.c_str(), -1, &stmt, nullptr);

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        int ID = sqlite3_column_int(stmt, 0);
        int customerID = sqlite3_column_int(stmt, 1);
        string status = (const char*)sqlite3_column_text(stmt, 3);
        string date = (const char*)sqlite3_column_text(stmt, 4);
        double totalCost = sqlite3_column_double(stmt, 5);

        Order* order = new Order(nullptr, nullptr);
        order->setOrderID(ID);
        order->setStatus(status);
        orders.push_back(order);
    }

    sqlite3_finalize(stmt);
    return orders;
}

vector <Order*> OrderDAO::getOrdersByCustomer(int customerID) {
    vector <Order*> orders;

    string sql = "SELECT id, restaurant_id, status, order_date, total_price "
                 "FROM orders WHERE customer_id = " + to_string(customerID) + " "
                  "ORDER BY order_date DESC;";

    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(connect.getDatabase(), sql.c_str(), -1, &stmt, nullptr);

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        int orderID = sqlite3_column_int(stmt, 0);
        int restaurantID = sqlite3_column_int(stmt, 1);
        string status = (const char*)sqlite3_column_text(stmt, 2);
        string orderDate = (const char*)sqlite3_column_text(stmt, 3);
        double totalCost = sqlite3_column_double(stmt, 4);

        Order* order = new Order(nullptr, nullptr);
        order->setOrderID(orderID);
        order->setStatus(status);
        orders.push_back(order);
    }

    sqlite3_finalize(stmt);
    return orders;
}

bool OrderDAO::deleteOrder(int orderID) {
    string sql = "DELETE FROM orders WHERE id = " + to_string(orderID) + ";";
    return connect.execute(sql);
}


bool OrderDAO::updateOrderStatus(int ID, string& s) {
    string sql = "UPDATE orders SET status = '" + s + 
                 "' WHERE id = " + to_string(ID) + ";";

    return connect.execute(sql);
}

bool OrderDAO::saveOrderItem(int orderID, int ItemID, int count, double price) {
    string sql = "INSERT INTO order_items (order_id, item_id, quantity, price_at_order) "
                 "VALUES (" + to_string(orderID) + ", " +
                 to_string(ItemID) + ", " +
                 to_string(count) + ", " +
                 to_string(price) + ");";

    return connect.execute(sql);
}