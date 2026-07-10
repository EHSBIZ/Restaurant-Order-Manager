#include "../include/DatabaseConnection.h"
#include "../include/Restaurant.h"
#include "../include/OrderDAO.h"
#include "../include/ItemDAO.h"
#include "../include/User.h"
#include <sqlite3.h>

OrderDAO::OrderDAO(DatabaseConnection& cn) : connect(cn) {}

int OrderDAO::saveOrder(Order* order) {
    string sql = "INSERT INTO orders (customer_id, restaurant_id, status, total_price, "
                 "base_price, discount, shipping_cost, earned_points, level_at_order) "
                 "VALUES (" + to_string(order->getCustomer()->getID()) + ", " +
                  to_string(order->getRestaurant()->getID()) + ", '" +
                  order->getStatus() + "', " +
                  to_string(order->getTotalCost()) + ", " +
                  to_string(order->getBasePrice()) + ", " +
                  to_string(order->getDiscount()) + ", " +
                  to_string(order->getShippingCost()) + ", " +
                  to_string(order->getEarnedPoints()) + ", '" +
                  order->getLevelAtOrder() + "');";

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

Order* OrderDAO::getOrder(int orderID) const {
    string sql = "SELECT * FROM orders WHERE id = " + to_string(orderID) + ";";

    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(connect.getDatabase(), sql.c_str(), -1, &stmt, nullptr);

    Order* order = nullptr;

    if (sqlite3_step(stmt) == SQLITE_ROW) {
        int ID = sqlite3_column_int(stmt, 0);
        // int customerID = sqlite3_column_int(stmt, 1);
        // int restaurantID = sqlite3_column_int(stmt, 2);
        string status = (const char*)sqlite3_column_text(stmt, 3);
        // string date = (const char*)sqlite3_column_text(stmt, 4);
        // double totalCost = sqlite3_column_double(stmt, 5);

        order = new Order(nullptr, nullptr);
        order->setOrderID(ID);
        order->setStatus(status);
    }

    sqlite3_finalize(stmt);
    return order;
}

vector <Order*> OrderDAO::getOrdersByRestaurant(int restID) const {
    vector <Order*> orders;
    string sql = "SELECT o.id, o.status, u.name "
                 "FROM orders o JOIN users u ON o.customer_id = u.id "
                 "WHERE o.restaurant_id = " + to_string(restID) + ";";

    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(connect.getDatabase(), sql.c_str(), -1, &stmt, nullptr);

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        int ID = sqlite3_column_int(stmt, 0);
        string status = (const char*)sqlite3_column_text(stmt, 1);
        string name = (const char*)sqlite3_column_text(stmt, 2);

        Customer* customer = new Customer(name, -1, nullptr);
        Order* order = new Order(customer, nullptr);
        order->setOrderID(ID);
        order->setStatus(status);
        orders.push_back(order);
    }

    sqlite3_finalize(stmt);
    return orders;
}

vector <Order*> OrderDAO::getOrdersByCustomer(int customerID) const {
    vector <Order*> orders;

    string sql = "SELECT id, restaurant_id, status, order_date, total_price "
                 "FROM orders WHERE customer_id = " + to_string(customerID) + " "
                  "ORDER BY order_date DESC;";

    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(connect.getDatabase(), sql.c_str(), -1, &stmt, nullptr);

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        int orderID = sqlite3_column_int(stmt, 0);
        string status = (const char*)sqlite3_column_text(stmt, 2);

        Order* order = new Order(nullptr, nullptr);
        order->setOrderID(orderID);
        order->setStatus(status);

        string itemSql = "SELECT i.id, i.name, i.info, i.cost, i.type, i.is_available, "
                         "i.food_prep_time, i.drink_volume "
                         "FROM order_items oi JOIN items i ON oi.item_id = i.id "
                         "WHERE oi.order_id = " + to_string(orderID) + ";";

        sqlite3_stmt* itemStmt;
        sqlite3_prepare_v2(connect.getDatabase(), itemSql.c_str(), -1, &itemStmt, nullptr);

        while (sqlite3_step(itemStmt) == SQLITE_ROW) {
                int iid = sqlite3_column_int(itemStmt, 0);
                string iname = (const char*)sqlite3_column_text(itemStmt, 1);
                string iinfo = (const char*)sqlite3_column_text(itemStmt, 2);
                double icost = sqlite3_column_double(itemStmt, 3);
                string itype = (const char*)sqlite3_column_text(itemStmt, 4);
                int iavail = sqlite3_column_int(itemStmt, 5);
                int prepTime = sqlite3_column_int(itemStmt, 6);
                int volume = sqlite3_column_int(itemStmt, 7);

                Item* item = nullptr;

                if (itype == "food")
                    item = new Food(iid, iname, iinfo, icost, itype, iavail, prepTime);
                else if (itype == "drink")
                    item = new Drink(iid, iname, iinfo, icost, itype, iavail, volume);
                else
                    item = new Other(iid, iname, iinfo, icost, itype, iavail);

                order->addItem(item);
            }

        sqlite3_finalize(itemStmt);
        order->setOwnItems(true);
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

vector <pair<int, int>> OrderDAO::getOrderItems(int orderID) const {
    vector <pair<int, int>> items;

    string sql = "SELECT item_id, quantity FROM order_items WHERE order_id = " + to_string(orderID) + ";";

    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(connect.getDatabase(), sql.c_str(), -1, &stmt, nullptr);

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        int itemID = sqlite3_column_int(stmt, 0);
        int quantity = sqlite3_column_int(stmt, 1);
        items.push_back({itemID, quantity});
    }

    sqlite3_finalize(stmt);
    return items;
}

bool OrderDAO::getOrderPointsInfo(int orderID, int& customerID, int& earnedPoints) const {
    string sql = "SELECT customer_id, earned_points FROM orders WHERE id = "
                 + to_string(orderID) + ";";

    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(connect.getDatabase(), sql.c_str(), -1, &stmt, nullptr);

    bool found = false;

    if (sqlite3_step(stmt) == SQLITE_ROW) {
        customerID = sqlite3_column_int(stmt, 0);
        earnedPoints = sqlite3_column_int(stmt, 1);
        found = true;
    }

    sqlite3_finalize(stmt);
    return found;
}

bool OrderDAO::hasNightOrder(int customerID) const {
    string sql = "SELECT COUNT(*) FROM orders WHERE customer_id = " + to_string(customerID) +
                 " AND status != 'cancelled' AND "
                 "(CAST(strftime('%H', order_date) AS INTEGER) >= 20 "
                 "OR CAST(strftime('%H', order_date) AS INTEGER) < 6);";

    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(connect.getDatabase(), sql.c_str(), -1, &stmt, nullptr);

    bool found = false;

    if (sqlite3_step(stmt) == SQLITE_ROW)
        found = (sqlite3_column_int(stmt, 0) > 0);

    sqlite3_finalize(stmt);
    return found;
}

int OrderDAO::getDaysSinceLastOrder(int customerID) const {
    string sql = "SELECT CAST(julianday('now','localtime') - julianday(MAX(order_date)) AS INTEGER) "
                 "FROM orders WHERE customer_id = " + to_string(customerID) +
                 " AND status != 'cancelled';";

    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(connect.getDatabase(), sql.c_str(), -1, &stmt, nullptr);

    int days = -1;

    if (sqlite3_step(stmt) == SQLITE_ROW) 
        if (sqlite3_column_type(stmt, 0) != SQLITE_NULL)
            days = sqlite3_column_int(stmt, 0);

    sqlite3_finalize(stmt);

    return days;
}