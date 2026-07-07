#ifndef USERDAO_H
#define USERDAO_H
#include <bits/stdc++.h>

#include "DatabaseConnection.h"
#include "User.h"

class UserDAO {
    private:
        DatabaseConnection& connect;

    public:
        UserDAO(DatabaseConnection& cn);

        bool addUser(User* user, const string& role);
        int getUserByName(const string& name);
        bool userExists(const string& name);
        bool userIDExists(int userID);
        string getUserRole(const string& name);

        bool updateUserLevel(int userID, int points, const string& level);
        bool saveLevelHistory(int userID, const string& oldLevel, const string& newLevel);

        bool updateUserPoints(int userID, int newPoints);
        bool updateUserLevel(int userID, const string& newLevel);
        string calculateLevel(int points);
        User* getUserByID(int userID);
        map <string, int> getLevelDistribution();

        string getUserRoleByID(int userID);
};

#endif