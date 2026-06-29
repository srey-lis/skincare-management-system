#include "AppointmentManager.h"
#include "sqlite3.h"
using namespace std;

bool AppointmentManager::addAppointment(int customerId, string appointmentDate) {
    sqlite3* db;
    sqlite3_open("cosmetic.db", &db);

    string sql = "INSERT INTO Appointments (CustomerID, AppointmentDate, Status) VALUES (?, ?, 'Pending');";
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr);
    sqlite3_bind_int(stmt, 1, customerId);
    sqlite3_bind_text(stmt, 2, appointmentDate.c_str(), -1, SQLITE_STATIC);

    bool success = (sqlite3_step(stmt) == SQLITE_DONE);
    sqlite3_finalize(stmt);
    sqlite3_close(db);
    return success;
}

bool AppointmentManager::updateStatus(int appointmentId, string status) {
    sqlite3* db;
    sqlite3_open("cosmetic.db", &db);

    string sql = "UPDATE Appointments SET Status = ? WHERE AppointmentID = ?;";
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr);
    sqlite3_bind_text(stmt, 1, status.c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_int(stmt, 2, appointmentId);

    bool success = (sqlite3_step(stmt) == SQLITE_DONE);
    sqlite3_finalize(stmt);
    sqlite3_close(db);
    return success;
}

bool AppointmentManager::deleteAppointment(int appointmentId) {
    sqlite3* db;
    sqlite3_open("cosmetic.db", &db);

    string sql = "DELETE FROM Appointments WHERE AppointmentID = ?;";
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr);
    sqlite3_bind_int(stmt, 1, appointmentId);

    bool success = (sqlite3_step(stmt) == SQLITE_DONE);
    sqlite3_finalize(stmt);
    sqlite3_close(db);
    return success;
}

vector<AppointmentInfo> AppointmentManager::getAllAppointments() {
    sqlite3* db;
    sqlite3_open("cosmetic.db", &db);

    vector<AppointmentInfo> list;
    string sql = "SELECT AppointmentID, CustomerID, AppointmentDate, Status FROM Appointments;";
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr);

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        AppointmentInfo a;
        a.appointmentId = sqlite3_column_int(stmt, 0);
        a.customerId = sqlite3_column_int(stmt, 1);
        a.appointmentDate = (const char*)sqlite3_column_text(stmt, 2);
        a.status = (const char*)sqlite3_column_text(stmt, 3);
        list.push_back(a);
    }

    sqlite3_finalize(stmt);
    sqlite3_close(db);
    return list;
}

vector<AppointmentInfo> AppointmentManager::getAppointmentsByCustomer(int customerId) {
    sqlite3* db;
    sqlite3_open("cosmetic.db", &db);

    vector<AppointmentInfo> list;
    string sql = "SELECT AppointmentID, CustomerID, AppointmentDate, Status FROM Appointments WHERE CustomerID = ?;";
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr);
    sqlite3_bind_int(stmt, 1, customerId);

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        AppointmentInfo a;
        a.appointmentId = sqlite3_column_int(stmt, 0);
        a.customerId = sqlite3_column_int(stmt, 1);
        a.appointmentDate = (const char*)sqlite3_column_text(stmt, 2);
        a.status = (const char*)sqlite3_column_text(stmt, 3);
        list.push_back(a);
    }

    sqlite3_finalize(stmt);
    sqlite3_close(db);
    return list;
}