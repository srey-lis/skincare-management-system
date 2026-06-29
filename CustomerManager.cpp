#include "CustomerManager.h"
#include "sqlite3.h"
#include <iostream>
using namespace std;

bool CustomerManager::addCustomer(int userId, string fullName, string phone, string gender) {
    sqlite3* db;
    sqlite3_open("cosmetic.db", &db);

    string sql = "INSERT INTO Customers (UserID, FullName, Phone, Gender) VALUES (?, ?, ?, ?);";
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr);
    sqlite3_bind_int(stmt, 1, userId);
    sqlite3_bind_text(stmt, 2, fullName.c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 3, phone.c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 4, gender.c_str(), -1, SQLITE_STATIC);

    bool success = (sqlite3_step(stmt) == SQLITE_DONE);
    sqlite3_finalize(stmt);
    sqlite3_close(db);
    return success;
}

bool CustomerManager::updateCustomer(int customerId, string fullName, string phone, string gender) {
    sqlite3* db;
    sqlite3_open("cosmetic.db", &db);

    string sql = "UPDATE Customers SET FullName = ?, Phone = ?, Gender = ? WHERE CustomerID = ?;";
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr);
    sqlite3_bind_text(stmt, 1, fullName.c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 2, phone.c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 3, gender.c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_int(stmt, 4, customerId);

    bool success = (sqlite3_step(stmt) == SQLITE_DONE);
    sqlite3_finalize(stmt);
    sqlite3_close(db);
    return success;
}

bool CustomerManager::deleteCustomer(int customerId) {
    sqlite3* db;
    sqlite3_open("cosmetic.db", &db);

    string sql = "DELETE FROM Customers WHERE CustomerID = ?;";
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr);
    sqlite3_bind_int(stmt, 1, customerId);

    bool success = (sqlite3_step(stmt) == SQLITE_DONE);
    sqlite3_finalize(stmt);
    sqlite3_close(db);
    return success;
}

vector<CustomerInfo> CustomerManager::getAllCustomers() {
    sqlite3* db;
    sqlite3_open("cosmetic.db", &db);

    vector<CustomerInfo> customers;
    string sql = "SELECT CustomerID, UserID, FullName, Phone, Gender FROM Customers;";
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr);

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        CustomerInfo c;
        c.customerId = sqlite3_column_int(stmt, 0);
        c.userId = sqlite3_column_int(stmt, 1);
        c.fullName = (const char*)sqlite3_column_text(stmt, 2);
        const char* phone = (const char*)sqlite3_column_text(stmt, 3);
        const char* gender = (const char*)sqlite3_column_text(stmt, 4);
        c.phone = phone ? phone : "";
        c.gender = gender ? gender : "";
        customers.push_back(c);
    }

    sqlite3_finalize(stmt);
    sqlite3_close(db);
    return customers;
}

CustomerInfo CustomerManager::getCustomerByUserId(int userId) {
    sqlite3* db;
    sqlite3_open("cosmetic.db", &db);

    CustomerInfo c{0, 0, "", "", ""};
    string sql = "SELECT CustomerID, UserID, FullName, Phone, Gender FROM Customers WHERE UserID = ?;";
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr);
    sqlite3_bind_int(stmt, 1, userId);

    if (sqlite3_step(stmt) == SQLITE_ROW) {
        c.customerId = sqlite3_column_int(stmt, 0);
        c.userId = sqlite3_column_int(stmt, 1);
        c.fullName = (const char*)sqlite3_column_text(stmt, 2);
        const char* phone = (const char*)sqlite3_column_text(stmt, 3);
        const char* gender = (const char*)sqlite3_column_text(stmt, 4);
        c.phone = phone ? phone : "";
        c.gender = gender ? gender : "";
    }

    sqlite3_finalize(stmt);
    sqlite3_close(db);
    return c;
}