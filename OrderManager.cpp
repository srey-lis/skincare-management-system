#include "OrderManager.h"
#include "sqlite3.h"
using namespace std;

int OrderManager::createOrder(int customerId, string orderDate, vector<OrderItemInput> items) {
    sqlite3* db;
    sqlite3_open("cosmetic.db", &db);

    // Calculate total
    double total = 0;
    for (auto& item : items) total += item.price * item.quantity;

    // Insert into Orders
    string sql = "INSERT INTO Orders (CustomerID, OrderDate, TotalAmount, Status) VALUES (?, ?, ?, 'Pending');";
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr);
    sqlite3_bind_int(stmt, 1, customerId);
    sqlite3_bind_text(stmt, 2, orderDate.c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_double(stmt, 3, total);
    sqlite3_step(stmt);
    sqlite3_finalize(stmt);

    int orderId = (int)sqlite3_last_insert_rowid(db);

    // Insert each OrderItem
    string itemSql = "INSERT INTO OrderItems (OrderID, ProductID, Quantity, Price) VALUES (?, ?, ?, ?);";
    for (auto& item : items) {
        sqlite3_stmt* itemStmt;
        sqlite3_prepare_v2(db, itemSql.c_str(), -1, &itemStmt, nullptr);
        sqlite3_bind_int(itemStmt, 1, orderId);
        sqlite3_bind_int(itemStmt, 2, item.productId);
        sqlite3_bind_int(itemStmt, 3, item.quantity);
        sqlite3_bind_double(itemStmt, 4, item.price);
        sqlite3_step(itemStmt);
        sqlite3_finalize(itemStmt);

        // Reduce stock for that product
        string stockSql = "UPDATE Products SET Stock = Stock - ? WHERE ProductID = ?;";
        sqlite3_stmt* stockStmt;
        sqlite3_prepare_v2(db, stockSql.c_str(), -1, &stockStmt, nullptr);
        sqlite3_bind_int(stockStmt, 1, item.quantity);
        sqlite3_bind_int(stockStmt, 2, item.productId);
        sqlite3_step(stockStmt);
        sqlite3_finalize(stockStmt);
    }

    sqlite3_close(db);
    return orderId;
}

vector<OrderInfo> OrderManager::getAllOrders() {
    sqlite3* db;
    sqlite3_open("cosmetic.db", &db);

    vector<OrderInfo> list;
    string sql = "SELECT OrderID, CustomerID, OrderDate, TotalAmount, Status FROM Orders ORDER BY OrderID DESC;";
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr);

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        OrderInfo o;
        o.orderId = sqlite3_column_int(stmt, 0);
        o.customerId = sqlite3_column_int(stmt, 1);
        o.orderDate = (const char*)sqlite3_column_text(stmt, 2);
        o.totalAmount = sqlite3_column_double(stmt, 3);
        const char* st = (const char*)sqlite3_column_text(stmt, 4);
        o.status = st ? st : "Pending";
        list.push_back(o);
    }

    sqlite3_finalize(stmt);
    sqlite3_close(db);
    return list;
}

vector<OrderInfo> OrderManager::getOrdersByCustomer(int customerId) {
    sqlite3* db;
    sqlite3_open("cosmetic.db", &db);

    vector<OrderInfo> list;
    string sql = "SELECT OrderID, CustomerID, OrderDate, TotalAmount, Status FROM Orders WHERE CustomerID = ? ORDER BY OrderID DESC;";
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr);
    sqlite3_bind_int(stmt, 1, customerId);

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        OrderInfo o;
        o.orderId = sqlite3_column_int(stmt, 0);
        o.customerId = sqlite3_column_int(stmt, 1);
        o.orderDate = (const char*)sqlite3_column_text(stmt, 2);
        o.totalAmount = sqlite3_column_double(stmt, 3);
        const char* st2 = (const char*)sqlite3_column_text(stmt, 4);
        o.status = st2 ? st2 : "Pending";
        list.push_back(o);
    }

    sqlite3_finalize(stmt);
    sqlite3_close(db);
    return list;
}
bool OrderManager::updateOrderStatus(int orderId, string status) {
    sqlite3* db;
    sqlite3_open("cosmetic.db", &db);

    string sql = "UPDATE Orders SET Status = ? WHERE OrderID = ?;";
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr);
    sqlite3_bind_text(stmt, 1, status.c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_int(stmt, 2, orderId);

    bool ok = (sqlite3_step(stmt) == SQLITE_DONE);
    sqlite3_finalize(stmt);
    sqlite3_close(db);
    return ok;
}
