#include "Database.h"
#include "sqlite3.h"
#include <iostream>
using namespace std;

void initializeDatabase() {
    sqlite3* db;
    int exitCode = sqlite3_open("cosmetic.db", &db);  // creates the file if it doesn't exist

    if (exitCode) {
        cerr << "Error opening database: " << sqlite3_errmsg(db) << endl;
        return;
    }

    const char* sql = R"(
        CREATE TABLE IF NOT EXISTS Users (
            UserID INTEGER PRIMARY KEY AUTOINCREMENT,
            Username TEXT UNIQUE NOT NULL,
            Password TEXT NOT NULL,
            Role TEXT NOT NULL CHECK(Role IN ('Admin', 'Manager', 'Customer'))
        );

        CREATE TABLE IF NOT EXISTS Customers (
            CustomerID INTEGER PRIMARY KEY AUTOINCREMENT,
            UserID INTEGER NOT NULL,
            FullName TEXT NOT NULL,
            Phone TEXT,
            Gender TEXT,
            FOREIGN KEY (UserID) REFERENCES Users(UserID)
        );

        CREATE TABLE IF NOT EXISTS Products (
            ProductID INTEGER PRIMARY KEY AUTOINCREMENT,
            ProductName TEXT NOT NULL,
            Brand TEXT NOT NULL,
            Category TEXT NOT NULL,
            Price REAL NOT NULL,
            Stock INTEGER NOT NULL DEFAULT 0,
            ExpiryDate TEXT,
            ImageURL TEXT
        );

        CREATE TABLE IF NOT EXISTS Appointments (
            AppointmentID INTEGER PRIMARY KEY AUTOINCREMENT,
            CustomerID INTEGER NOT NULL,
            AppointmentDate TEXT NOT NULL,
            Status TEXT NOT NULL CHECK(Status IN ('Pending', 'Confirmed', 'Completed', 'Cancelled')),
            FOREIGN KEY (CustomerID) REFERENCES Customers(CustomerID)
        );

        CREATE TABLE IF NOT EXISTS Orders (
            OrderID INTEGER PRIMARY KEY AUTOINCREMENT,
            CustomerID INTEGER NOT NULL,
            OrderDate TEXT NOT NULL,
            TotalAmount REAL NOT NULL,
            Status TEXT NOT NULL DEFAULT 'Pending',
            FOREIGN KEY (CustomerID) REFERENCES Customers(CustomerID)
        );

        CREATE TABLE IF NOT EXISTS Categories (
            CategoryID INTEGER PRIMARY KEY AUTOINCREMENT,
            CategoryName TEXT UNIQUE NOT NULL
        );

        CREATE TABLE IF NOT EXISTS ActivityLogs (
            LogID INTEGER PRIMARY KEY AUTOINCREMENT,
            UserID INTEGER,
            Username TEXT NOT NULL,
            Action TEXT NOT NULL,
            Detail TEXT,
            LogTime TEXT NOT NULL DEFAULT (datetime('now'))
        );

        CREATE TABLE IF NOT EXISTS OrderItems (
            OrderItemID INTEGER PRIMARY KEY AUTOINCREMENT,
            OrderID INTEGER NOT NULL,
            ProductID INTEGER NOT NULL,
            Quantity INTEGER NOT NULL,
            Price REAL NOT NULL,
            FOREIGN KEY (OrderID) REFERENCES Orders(OrderID),
            FOREIGN KEY (ProductID) REFERENCES Products(ProductID)
        );
    )";

    char* errorMsg = nullptr;
    exitCode = sqlite3_exec(db, sql, nullptr, nullptr, &errorMsg);

    if (exitCode != SQLITE_OK) {
        cerr << "SQL error: " << errorMsg << endl;
        sqlite3_free(errorMsg);
    } else {
        cout << "Database initialized successfully!" << endl;
    }


    // Migrate: add Status column to Orders if it doesn't exist yet (for existing DBs)
    sqlite3_exec(db, "ALTER TABLE Orders ADD COLUMN Status TEXT NOT NULL DEFAULT 'Pending';", nullptr, nullptr, nullptr);

    // Migrate: add ImageURL column to Products if it doesn't exist yet (for existing DBs)
    sqlite3_exec(db, "ALTER TABLE Products ADD COLUMN ImageURL TEXT;", nullptr, nullptr, nullptr);

    // Insert default users if they don't exist
    const char* insertUsers = R"(
        INSERT OR IGNORE INTO Users (UserID, Username, Password, Role)
        VALUES
            (1, 'admin', 'admin123', 'Admin'),
            (2, 'manager', 'manager123', 'Manager'),
            (3, 'customer', 'customer123', 'Customer');
    )";

    exitCode = sqlite3_exec(db, insertUsers, nullptr, nullptr, &errorMsg);
    if (exitCode != SQLITE_OK) {
        cerr << "Error inserting default users: " << errorMsg << endl;
        sqlite3_free(errorMsg);
    } else {
        cout << "Default users created!" << endl;
    }

    // Seed default categories
    const char* insertCats = R"(
        INSERT OR IGNORE INTO Categories (CategoryName) VALUES
            ('Moisturizer'),('Serum'),('Sunscreen'),('Cleanser'),
            ('Toner'),('Lipstick'),('Foundation'),('Perfume'),('Eye Cream'),('Mask');
    )";
    sqlite3_exec(db, insertCats, nullptr, nullptr, nullptr);

    // Seed a few sample products if the table is empty
    const char* insertProducts = R"(
        INSERT INTO Products (ProductName, Brand, Category, Price, Stock, ExpiryDate)
        SELECT 'Lipstick', 'Dior', 'Lipstick', 50.0, 50, '2026-06-08'
        WHERE NOT EXISTS (SELECT 1 FROM Products);
        INSERT INTO Products (ProductName, Brand, Category, Price, Stock, ExpiryDate)
        SELECT 'Spray', 'Chanel', 'Perfume', 500.0, 59, '2026-06-15'
        WHERE NOT EXISTS (SELECT 1 FROM Products WHERE ProductName = 'Spray');
        INSERT INTO Products (ProductName, Brand, Category, Price, Stock, ExpiryDate)
        SELECT 'Foam Cleanser', 'Dior', 'Cleansing', 40.0, 500, '2026-06-29'
        WHERE NOT EXISTS (SELECT 1 FROM Products WHERE ProductName = 'Foam Cleanser');
    )";

    exitCode = sqlite3_exec(db, insertProducts, nullptr, nullptr, &errorMsg);
    if (exitCode != SQLITE_OK) {
        cerr << "Error seeding products: " << errorMsg << endl;
        sqlite3_free(errorMsg);
    }

    sqlite3_close(db);
}