#include <bits/stdc++.h>
#ifndef USERDAO_H
#define USERDAO_H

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
        string getUserRole(const string& name);
};

#endif