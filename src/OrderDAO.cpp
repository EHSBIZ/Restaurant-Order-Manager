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

    sql = "SELECT lst_insert_rowid();";
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(connect.getDatabase(), sql.c_str(), -1, &stmt, nullptr);

    int lastID = -1;

    if (sqlite3_step(stmt) == SQLITE_ROW)
        lastID = sqlite3_column_int(stmt, 0);

    sqlite3_finalize(stmt);
    return lastID;
}

// edaaaaaaaameeeeeeeeee ro benevis