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
        int getUserByName(const string& name) const;
        bool userExists(const string& name) const;
        bool userIDExists(int userID) const;
        string getUserRole(const string& name) const;

        bool updateUserLevel(int userID, int points, const string& level);
        bool saveLevelHistory(int userID, const string& oldLevel, const string& newLevel);

        bool updateUserPoints(int userID, int newPoints);
        bool updateUserLevel(int userID, const string& newLevel);
        string calculateLevel(int points) const;
        User* getUserByID(int userID) const;
        map <string, int> getLevelDistribution() const;

        string getUserRoleByID(int userID) const;

        vector <int> getAllCustomerIDs() const;
};

#endif