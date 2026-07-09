#include "../include/ItemDAO.h"
#include <sqlite3.h>

ItemDAO::ItemDAO(DatabaseConnection& cn) : connect(cn) {}

int ItemDAO::addItem(Item* item, int restID) {
    string sql = "INSERT INTO items (restaurant_id, name, info, cost, type, is_available";

    if (item->getType() == "food") {
        Food* food = dynamic_cast<Food*>(item);

        sql += ", food_prep_time) VALUES (" + to_string(restID) + ", '" +
               item->getName() + "', '" + item->getInfo() + "', " + 
               to_string(item->getCost()) + ", '" + item->getType() + "', " +
               to_string(item->getAvailable()) + ", " + to_string(food->getFoodPreTime()) + ");";
    }

    else if (item->getType() == "drink") {
        Drink* drink = dynamic_cast<Drink*>(item);

        sql += ", drink_volume) VALUES (" + to_string(restID) + ", '" +
               item->getName() + "', '" + item->getInfo() +  "', " + 
               to_string(item->getCost()) + ", '" + item->getType() + "', " +
               to_string(item->getAvailable()) + ", " + to_string(drink->getDrinkVolume()) + ");";
            }
            
    else {
        sql += ") VALUES (" + to_string(restID) + ", '" +
                item->getName() + "', '" + item->getInfo() +  "', " + 
                to_string(item->getCost()) + ", '" + item->getType() + "', " +
                to_string(item->getAvailable()) + ");";
    }

    if (!connect.execute(sql))
        return -1;

    string idSql = "SELECT last_insert_rowid();";

    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(connect.getDatabase(), idSql.c_str(), -1, &stmt, nullptr);

    int lastID = -1;

    if (sqlite3_step(stmt) == SQLITE_ROW)
        lastID = sqlite3_column_int(stmt, 0);

    sqlite3_finalize(stmt);

    return lastID;
}

vector <Item*> ItemDAO::getItemsByRest(int restID) const {
    vector <Item*> items;

    string sql = "SELECT * FROM items WHERE restaurant_id = " + to_string(restID) + ";";

    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(connect.getDatabase(), sql.c_str(), -1, &stmt, nullptr);

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        int id = sqlite3_column_int(stmt, 0);
        string name = (const char*)sqlite3_column_text(stmt, 2);
        string info = (const char*)sqlite3_column_text(stmt, 3);
        double cost = sqlite3_column_double(stmt, 4);
        string type = (const char*)sqlite3_column_text(stmt, 5);
        bool available = sqlite3_column_int(stmt, 6);
        int prepTime = sqlite3_column_int(stmt, 7);
        int volume = sqlite3_column_int(stmt, 8);

        Item* item = nullptr;

        if (type == "food")
            item = new Food(id, name, info, cost, type, available, prepTime);

        else if (type == "drink")
            item = new Drink(id, name, info, cost, type, available, volume);

        else 
            item = new Other(id, name, info, cost, type, available);

        items.push_back(item);
    }

    sqlite3_finalize(stmt);

    return items;
}

bool ItemDAO::updateItem(Item* item) {
    string sql = "UPDATE items SET name = '" + item->getName() +
                 "', info = '" + item->getInfo() +
                 "', cost = " + to_string(item->getCost()) +
                 ", is_available = " + to_string(item->getAvailable()) +
                 " WHERE id = " + to_string(item->getID()) + ";";

    return connect.execute(sql);
}

bool ItemDAO::deleteItem(int itemID) {
    string sql = "DELETE FROM items WHERE id = " + to_string(itemID) + ";";

    return connect.execute(sql);
}

bool ItemDAO::changeAvailability(int itemID, bool available) {
    string sql = "UPDATE items SET is_available = " + to_string(available) +
                 " WHERE id = " + to_string(itemID) + ";";

    return connect.execute(sql);
}

Item* ItemDAO::getItemById(int itemID) const {
    string sql = "SELECT * FROM items WHERE id = " + to_string(itemID) + ";";

    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(connect.getDatabase(), sql.c_str(), -1, &stmt, nullptr);
    Item* item = nullptr;

    if (sqlite3_step(stmt) == SQLITE_ROW) {
        int id = sqlite3_column_int(stmt, 0);
        string name = (const char*)sqlite3_column_text(stmt, 2);
        string info = (const char*)sqlite3_column_text(stmt, 3);
        double cost = sqlite3_column_double(stmt, 4);
        string type = (const char*)sqlite3_column_text(stmt, 5);
        bool available = sqlite3_column_int(stmt, 6);
        int prepTime = sqlite3_column_int(stmt, 7);
        int volume = sqlite3_column_int(stmt, 8);

        if (type == "food")
            item = new Food(id, name, info, cost, type, available, prepTime);

        else if (type == "drink")
            item = new Drink(id, name, info, cost, type, available, volume);

        else 
            item = new Other(id, name, info, cost, type, available);
    }

    sqlite3_finalize(stmt);

    return item;
}
