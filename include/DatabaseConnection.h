#ifndef DATABASECONNECTION_H
#define DATABASECONNECTION_H
#include <bits/stdc++.h>
using namespace std;

#include "sqlite3.h"

class DatabaseConnection {
    private:
        sqlite3* database;
        string databasePath;
        bool isOpen;

    public:
        DatabaseConnection(const string& path);
        ~DatabaseConnection();

        bool open();
        void close();
        bool connection() const;

        sqlite3* getDatabase() const;
        bool execute(const string& sql);
        
};

#endif