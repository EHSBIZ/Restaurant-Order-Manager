#include "../include/UserDAO.h"
#include <sqlite3.h>

UserDAO::UserDAO(DatabaseConnection& cn) : connect(cn) {}

bool UserDAO::addUser(User* user, const string& role) {
    string sql = "INSERT INTO users (name, role) VALUES('"
                 + user->getName() + "', '" + role + "');";

    return connect.execute(sql);
}

int UserDAO::getUserByName(const string& name) const {
    string sql = "SELECT id FROM users WHERE name = '" + name + "';";
    
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(connect.getDatabase(), sql.c_str(), -1, &stmt, nullptr);

    int id = -1;

    if (sqlite3_step(stmt) == SQLITE_ROW)
        id = sqlite3_column_int(stmt, 0);

    sqlite3_finalize(stmt);
    return id;
}

bool UserDAO::userExists(const string& name) const {
    string sql = "SELECT id FROM users WHERE name = '" + name + "';";

    sqlite3_stmt* stmt;

    sqlite3_prepare_v2(connect.getDatabase(), sql.c_str(), -1, &stmt, nullptr);

    bool exists = (sqlite3_step(stmt) == SQLITE_ROW);
    sqlite3_finalize(stmt);

    return exists;
}

bool UserDAO::userIDExists(int userID) const {
    string sql = "SELECT id FROM users WHERE id = " + to_string(userID) + ";";

    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(connect.getDatabase(), sql.c_str(), -1, &stmt, nullptr);

    bool exists = (sqlite3_step(stmt) == SQLITE_ROW);
    sqlite3_finalize(stmt);

    return exists;
}

string UserDAO::getUserRole(const string& name) const {
    string sql = "SELECT role FROM users WHERE name = '" + name + "';";

    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(connect.getDatabase(), sql.c_str(), -1, &stmt, nullptr);

    string role = "";

    if (sqlite3_step(stmt) == SQLITE_ROW)
        role = (const char*)sqlite3_column_text(stmt, 0);
    
    sqlite3_finalize(stmt);
    return role;
}

bool UserDAO::updateUserLevel(int userID, int points, const string& level) {
    string sql = "UPDATE users SET loyalty_points = " + to_string(points) + 
                 ", membership_level = '" + level +
                 "' WHERE id = " + to_string(userID) + ";";

    return connect.execute(sql);
}

bool UserDAO::saveLevelHistory(int userID, const string& oldLevel, const string& newLevel) {
    string sql = "INSERT INTO level_history (user_id, old_level, new_level) "
                 "VALUES (" + to_string(userID) + ", '" +
                oldLevel + "', '" + newLevel + "');";

    return connect.execute(sql);
}

bool UserDAO::updateUserPoints(int userID, int newPoints) {
    string sql = "UPDATE users SET loyalty_points = " + to_string(newPoints) +
                   " WHERE id = " + to_string(userID);

    return connect.execute(sql);
}

bool UserDAO::updateUserLevel(int userID, const string& newLevel) {
    string sql = "UPDATE users SET membership_level = '" + newLevel +
                 "' WHERE id = " + to_string(userID);
                 
    return connect.execute(sql);
}

string UserDAO::calculateLevel(int points) const {
    if (points >= 700) 
        return "VIP";
    else if (points >= 300) 
        return "Gold";
    else if (points >= 100) 
        return "Silver";
    else 
        return "Normal";
}

User* UserDAO::getUserByID(int userID) const {
    string sql = "SELECT id, name, role, loyalty_points, membership_level FROM users WHERE id = "
    + to_string(userID);

    sqlite3_stmt* stmt;

    if (sqlite3_prepare_v2(connect.getDatabase(), sql.c_str(), -1, &stmt, nullptr) != SQLITE_OK)
        return nullptr;

    User* user = nullptr;

    if (sqlite3_step(stmt) == SQLITE_ROW) {
        int id = sqlite3_column_int(stmt, 0);
        string name = (const char*)sqlite3_column_text(stmt, 1);
        string role = (const char*)sqlite3_column_text(stmt, 2);
        int points = sqlite3_column_int(stmt, 3);
        string level = (const char*)sqlite3_column_text(stmt, 4);

        if (role == "customer") {
            Customer* customer = new Customer(name, id, &connect);

            customer->setLoyaltyPoints(points);
            customer->setMemberShipLevel(level);

            user = customer;
        }

        else 
            user = new User(name, id);
    }

    sqlite3_finalize(stmt);
    return user;
}

map <string, int> UserDAO::getLevelDistribution() const {
    map <string, int> dist;

    string sql = "SELECT membership_level, COUNT(*) FROM users "
                 "WHERE role = 'customer' GROUP BY membership_level;";


    sqlite3_stmt* stmt;

    if (sqlite3_prepare_v2(connect.getDatabase(), sql.c_str(), -1, &stmt, nullptr) != SQLITE_OK)
        return dist;

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        string level = (const char*)sqlite3_column_text(stmt, 0);
        int count = sqlite3_column_int(stmt, 1);

        dist[level] = count;
    }

    sqlite3_finalize(stmt);
    return dist;
}

string UserDAO::getUserRoleByID(int userID) const {
    string sql = "SELECT role FROM users WHERE id = " + to_string(userID) + ";";

    sqlite3_stmt* stmt;

    sqlite3_prepare_v2(connect.getDatabase(), sql.c_str(), -1, &stmt, nullptr);

    string role = "";

    if (sqlite3_step(stmt) == SQLITE_ROW)
        role = (const char*)sqlite3_column_text(stmt, 0);

    sqlite3_finalize(stmt);

    return role;
}

vector <int> UserDAO::getAllCustomerIDs() const {
    vector <int> ids;

    string sql = "SELECT id FROM users WHERE role = 'customer';";

    sqlite3_stmt* stmt;

    sqlite3_prepare_v2(connect.getDatabase(), sql.c_str(), -1, &stmt, nullptr);

    while (sqlite3_step(stmt) == SQLITE_ROW) 
        ids.push_back(sqlite3_column_int(stmt, 0));

    sqlite3_finalize(stmt);
    return ids;
}