#include "../include/DatabaseConnection.h"

DatabaseConnection::DatabaseConnection(const string& path) : databasePath(path) {}

DatabaseConnection::~DatabaseConnection() {
    close();
}

bool DatabaseConnection::open() {
    int rcode = sqlite3_open(databasePath.c_str(), &database);

    if (rcode != SQLITE_OK) {
        cerr << "Can't open Database: " << sqlite3_errmsg(database) << "\n";
        isOpen = false;
        return false;
    }

    cout << "Database connected successfully!\n";

    isOpen = true;
    return true;
}

void DatabaseConnection::close() {
    if (database) {
        sqlite3_close(database);
        database = nullptr;
    }

    isOpen = false;
}

bool DatabaseConnection::connection() const {
    return isOpen && (database != nullptr);
}

sqlite3* DatabaseConnection::getDatabase() const {
    return database;
}

bool DatabaseConnection::execute(const string& sql) {
    if (connection() == 0)
        return false;

    char* errorMsg = nullptr;

    int rcode = sqlite3_exec(database, sql.c_str(), nullptr, nullptr, &errorMsg);

    if (rcode != SQLITE_OK) {
        cerr << "SQL Error: " << errorMsg << "\n";
        sqlite3_free(errorMsg);
        return false;
    }

    return true;
}

