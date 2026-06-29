// ProductManager.cpp
#include "ProductManager.h"
#include "sqlite3.h"
#include <iostream>
using namespace std;

// Same database file every other manager class uses.
static const char* DB_FILE = "cosmetic.db";

// The constructor used to load products.txt into memory. We don't need
// that anymore since every call below talks straight to SQLite, but we
// keep the constructor around so main.cpp doesn't need to change.
ProductManager::ProductManager() {}

bool ProductManager::addProduct(string name, string brand, string category,
                                 double price, int quantity, string expiryDate, string imageUrl) {
    sqlite3* db;
    // Open (or create) the database file.
    sqlite3_open(DB_FILE, &db);

    // "?" placeholders avoid SQL injection — never paste user input directly into the query string.
    string sql = "INSERT INTO Products (ProductName, Brand, Category, Price, Stock, ExpiryDate, ImageURL) "
                 "VALUES (?, ?, ?, ?, ?, ?, ?);";
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr);

    // Bind each "?" in order. SQLITE_STATIC/TRANSIENT tell SQLite whether
    // it needs to make its own copy of the string (TRANSIENT = yes, safer
    // for local std::string variables that go out of scope).
    sqlite3_bind_text(stmt, 1, name.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 2, brand.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 3, category.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_double(stmt, 4, price);
    sqlite3_bind_int(stmt, 5, quantity);
    sqlite3_bind_text(stmt, 6, expiryDate.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 7, imageUrl.c_str(), -1, SQLITE_TRANSIENT);

    // sqlite3_step actually runs the statement. SQLITE_DONE means an
    // INSERT/UPDATE/DELETE finished successfully (no rows to return).
    bool success = (sqlite3_step(stmt) == SQLITE_DONE);

    sqlite3_finalize(stmt); // release the prepared statement
    sqlite3_close(db);      // close the connection
    return success;
}

bool ProductManager::deleteProduct(int id) {
    sqlite3* db;
    sqlite3_open(DB_FILE, &db);

    string sql = "DELETE FROM Products WHERE ProductID = ?;";
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr);
    sqlite3_bind_int(stmt, 1, id);

    sqlite3_step(stmt);
    // sqlite3_changes() tells us how many rows the last statement actually
    // affected. If it's 0, the ID didn't exist, so report "not found".
    bool success = (sqlite3_changes(db) > 0);

    sqlite3_finalize(stmt);
    sqlite3_close(db);
    return success;
}

bool ProductManager::updateProduct(int id, string name, string brand, string category,
                                    double price, int quantity, string expiryDate, string imageUrl) {
    sqlite3* db;
    sqlite3_open(DB_FILE, &db);

    string sql = "UPDATE Products SET ProductName = ?, Brand = ?, Category = ?, "
                 "Price = ?, Stock = ?, ExpiryDate = ?, ImageURL = ? WHERE ProductID = ?;";
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr);
    sqlite3_bind_text(stmt, 1, name.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 2, brand.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 3, category.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_double(stmt, 4, price);
    sqlite3_bind_int(stmt, 5, quantity);
    sqlite3_bind_text(stmt, 6, expiryDate.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 7, imageUrl.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(stmt, 8, id);

    sqlite3_step(stmt);
    bool success = (sqlite3_changes(db) > 0);

    sqlite3_finalize(stmt);
    sqlite3_close(db);
    return success;
}

// Helper used internally to turn one SQLite result row into a Product object.
// Keeping this in one place avoids repeating the same 7 lines in every function below.
static Product rowToProduct(sqlite3_stmt* stmt) {
    int id = sqlite3_column_int(stmt, 0);
    string name = (const char*)sqlite3_column_text(stmt, 1);
    string brand = (const char*)sqlite3_column_text(stmt, 2);
    string category = (const char*)sqlite3_column_text(stmt, 3);
    double price = sqlite3_column_double(stmt, 4);
    int stock = sqlite3_column_int(stmt, 5);
    const char* expiryRaw = (const char*)sqlite3_column_text(stmt, 6);
    string expiry = expiryRaw ? expiryRaw : "";
    const char* imageRaw = (const char*)sqlite3_column_text(stmt, 7);
    string image = imageRaw ? imageRaw : "";
    return Product(id, name, brand, category, price, stock, expiry, image);
}

// Returns a heap-allocated Product if found, or nullptr if no product has that ID.
// NOTE: the caller is responsible for calling `delete` on the pointer once done,
// since nothing else in this codebase currently calls this function.
Product* ProductManager::findProductById(int id) {
    sqlite3* db;
    sqlite3_open(DB_FILE, &db);

    string sql = "SELECT ProductID, ProductName, Brand, Category, Price, Stock, ExpiryDate, ImageURL "
                 "FROM Products WHERE ProductID = ?;";
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr);
    sqlite3_bind_int(stmt, 1, id);

    Product* result = nullptr;
    if (sqlite3_step(stmt) == SQLITE_ROW) {
        result = new Product(rowToProduct(stmt));
    }

    sqlite3_finalize(stmt);
    sqlite3_close(db);
    return result;
}

vector<Product> ProductManager::searchByName(string keyword) {
    sqlite3* db;
    sqlite3_open(DB_FILE, &db);

    vector<Product> results;
    // LIKE with % wildcards does a "contains" search. We wrap the keyword in
    // %...% in C++ rather than the SQL string itself, so it's still bound
    // safely instead of being concatenated into the query.
    string sql = "SELECT ProductID, ProductName, Brand, Category, Price, Stock, ExpiryDate, ImageURL "
                 "FROM Products WHERE ProductName LIKE ?;";
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr);

    string pattern = "%" + keyword + "%";
    sqlite3_bind_text(stmt, 1, pattern.c_str(), -1, SQLITE_TRANSIENT);

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        results.push_back(rowToProduct(stmt));
    }

    sqlite3_finalize(stmt);
    sqlite3_close(db);
    return results;
}

vector<Product> ProductManager::getAllProducts() const {
    sqlite3* db;
    sqlite3_open(DB_FILE, &db);

    vector<Product> products;
    string sql = "SELECT ProductID, ProductName, Brand, Category, Price, Stock, ExpiryDate, ImageURL FROM Products;";
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr);

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        products.push_back(rowToProduct(stmt));
    }

    sqlite3_finalize(stmt);
    sqlite3_close(db);
    return products;
}

vector<Product> ProductManager::getLowStockProducts(int threshold) const {
    sqlite3* db;
    sqlite3_open(DB_FILE, &db);

    vector<Product> low;
    string sql = "SELECT ProductID, ProductName, Brand, Category, Price, Stock, ExpiryDate, ImageURL "
                 "FROM Products WHERE Stock <= ?;";
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr);
    sqlite3_bind_int(stmt, 1, threshold);

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        low.push_back(rowToProduct(stmt));
    }

    sqlite3_finalize(stmt);
    sqlite3_close(db);
    return low;
}
