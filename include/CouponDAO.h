#ifndef COUPONDAO_H
#define COUPONDAO_H
#include <bits/stdc++.h>
#include "DatabaseConnection.h"
using namespace std;

class CouponDAO {
    private:
        DatabaseConnection& connect;

    public:
        CouponDAO(DatabaseConnection& cn);

        int getIssuedCountofMonth(int userID) const;
        bool issueCoupon(int userID, double disPercent, const string& code);
        vector <pair <int, double>> getUnusedCoup(int userID) const;
        bool useCoupon(int couponID);
};

#endif