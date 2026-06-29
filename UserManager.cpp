#include "UserManager.h"
#include "sqlite3.h"
#include <string>
#include <vector>

LoginResult UserManager::login(string username, string password) {
    sqlite3* db;
    if (sqlite3_open("cosmetic.db", &db) != SQLITE_OK) {
        LoginResult result{false, -1, ""};
        sqlite3_close(db);
        return result;
    }

    const char* sql = "SELECT UserID, Role FROM Users WHERE Username = ? AND Password = ?;";
    sqlite3_stmt* stmt = nullptr;
    sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);
    sqlite3_bind_text(stmt, 1, username.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 2, password.c_str(), -1, SQLITE_TRANSIENT);

    LoginResult result;
    result.success = false;
    result.userId = -1;

    if (sqlite3_step(stmt) == SQLITE_ROW) {
        result.success = true;
        result.userId = sqlite3_column_int(stmt, 0);
        result.role = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));
    }

    sqlite3_finalize(stmt);
    sqlite3_close(db);
    return result;
}

bool UserManager::createUser(string username, string password, string role) {
    sqlite3* db;
    if (sqlite3_open("cosmetic.db", &db) != SQLITE_OK) {
        sqlite3_close(db);
        return false;
    }

    const char* sql = "INSERT INTO Users (Username, Password, Role) VALUES (?, ?, ?);";
    sqlite3_stmt* stmt = nullptr;
    sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);
    sqlite3_bind_text(stmt, 1, username.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 2, password.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 3, role.c_str(), -1, SQLITE_TRANSIENT);

    bool success = (sqlite3_step(stmt) == SQLITE_DONE);
    sqlite3_finalize(stmt);
    sqlite3_close(db);
    return success;
}

vector<UserInfo> UserManager::getUsersByRole(string role) {
    sqlite3* db;
    sqlite3_open("cosmetic.db", &db);

    vector<UserInfo> users;
    string sql = "SELECT UserID, Username, Role FROM Users WHERE Role = ?;";
    sqlite3_stmt* stmt;

    sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr);
    sqlite3_bind_text(stmt, 1, role.c_str(), -1, SQLITE_STATIC);

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        UserInfo u;
        u.userId = sqlite3_column_int(stmt, 0);
        u.username = (const char*)sqlite3_column_text(stmt, 1);
        u.role = (const char*)sqlite3_column_text(stmt, 2);
        users.push_back(u);
    }

    sqlite3_finalize(stmt);
    sqlite3_close(db);
    return users;
}

bool UserManager::deleteUser(int userId) {
    sqlite3* db;
    sqlite3_open("cosmetic.db", &db);

    string sql = "DELETE FROM Users WHERE UserID = ?;";
    sqlite3_stmt* stmt;

    sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr);
    sqlite3_bind_int(stmt, 1, userId);

    bool success = (sqlite3_step(stmt) == SQLITE_DONE);

    sqlite3_finalize(stmt);
    sqlite3_close(db);
    return success;
}
UserInfo UserManager::getUserByUsername(string username) {
    sqlite3* db;
    sqlite3_open("cosmetic.db", &db);

    UserInfo u{0, "", ""};
    string sql = "SELECT UserID, Username, Role FROM Users WHERE Username = ?;";
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr);
    sqlite3_bind_text(stmt, 1, username.c_str(), -1, SQLITE_TRANSIENT);

    if (sqlite3_step(stmt) == SQLITE_ROW) {
        u.userId   = sqlite3_column_int(stmt, 0);
        u.username = (const char*)sqlite3_column_text(stmt, 1);
        u.role     = (const char*)sqlite3_column_text(stmt, 2);
    }

    sqlite3_finalize(stmt);
    sqlite3_close(db);
    return u;
}
