#include "../include/CouponDAO.h"
#include <sqlite3.h>

CouponDAO::CouponDAO(DatabaseConnection& cn) : connect(cn) {}

int CouponDAO::getIssuedCountofMonth(int userID) const {
    string sql = "SELECT COUNT(*) FROM coupons WHERE user_id = " + to_string(userID) +
                 " AND strftime('%Y-%m', issued_date) = strftime('%Y-%m', 'now', 'localtime');";

    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(connect.getDatabase(), sql.c_str(), -1, &stmt, nullptr);

    int count = 0;

    if (sqlite3_step(stmt) == SQLITE_ROW)
        count = sqlite3_column_int(stmt, 0);

    sqlite3_finalize(stmt);
    return count;
}

bool CouponDAO::issueCoupon(int userID, double disPercent, const string& code) {
    string sql = "INSERT INTO coupons (user_id, code, discount_percent) VALUES (" +
                 to_string(userID) + ", '" + code + "', " + to_string(disPercent) + ");";

    return connect.execute(sql);
}

vector <pair <int, double>> CouponDAO::getUnusedCoup(int userID) const {
    vector <pair <int, double>> coupons;
    
    string sql = "SELECT id, discount_percent FROM coupons WHERE user_id = " +
                 to_string(userID) + " AND is_used = 0;";

    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(connect.getDatabase(), sql.c_str(), -1, &stmt, nullptr);

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        int id = sqlite3_column_int(stmt, 0);
        double discount = sqlite3_column_double(stmt, 1);
        coupons.push_back({id, discount});
    }

    sqlite3_finalize(stmt);
    return coupons;
}

bool CouponDAO::useCoupon(int couponID) {
    string sql = "UPDATE coupons SET is_used = 1 WHERE id = " + to_string(couponID) + ";";

    return connect.execute(sql);
}