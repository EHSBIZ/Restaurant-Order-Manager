#include "../include/UserDAO.h"
#include <sqlite3.h>

UserDAO::UserDAO(DatabaseConnection& cn) : connect(cn) {}

bool UserDAO::addUser(User* user, const string& role) {
    string sql = "INSERT INTO users (name, role) VALUES('"
                 + user->getName() + "', '" + role + "');";

    return connect.execute(sql);
}

int UserDAO::getUserByName(const string& name) {
    string sql = "SELECT id FROM users WHERE name = '" + name + "';";
    
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(connect.getDatabase(), sql.c_str(), -1, &stmt, nullptr);

    int id = -1;

    if (sqlite3_step(stmt) == SQLITE_ROW)
        id = sqlite3_column_int(stmt, 0);

    sqlite3_finalize(stmt);
    return id;
}

bool UserDAO::userExists(const string& name) {
    string sql = "SELECT id FROM users WHERE name = '" + name + "';";

    sqlite3_stmt* stmt;

    sqlite3_prepare_v2(connect.getDatabase(), sql.c_str(), -1, &stmt, nullptr);

    bool exists = (sqlite3_step(stmt) == SQLITE_ROW);
    sqlite3_finalize(stmt);

    return exists;
}

string UserDAO::getUserRole(const string& name) {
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