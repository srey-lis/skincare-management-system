#include "httplib.h"
#include "AppointmentManager.h"
#include "OrderManager.h"
#include "json.hpp"
#include "Database.h"
#include "CustomerManager.h"
#include "UserManager.h"
#include "ProductManager.h"
#include "sqlite3.h"
#include <fstream>
#include <iostream>
#include <iterator>

using json = nlohmann::json;
using namespace std;

static void serveHtmlFile(const string& path, httplib::Response& res) {
    ifstream ifs(path, ios::binary);
    if (!ifs) {
        res.status = 404;
        res.set_content("Not found", "text/plain");
        return;
    }
    string content((istreambuf_iterator<char>(ifs)), istreambuf_iterator<char>());
    res.set_content(move(content), "text/html");
}

int main() {
    initializeDatabase();

    httplib::Server svr;
    ProductManager manager;
    UserManager userManager;
    CustomerManager customerManager;
    AppointmentManager appointmentManager;
    OrderManager orderManager;

    // CORS headers - must be set before listen()
    svr.set_default_headers({
        {"Access-Control-Allow-Origin", "*"},
        {"Access-Control-Allow-Methods", "GET, POST, PUT, DELETE, OPTIONS"},
        {"Access-Control-Allow-Headers", "Content-Type"}
    });

    svr.set_mount_point("/", "./public");

    svr.Get("/", [&](const httplib::Request&, httplib::Response& res) {
        serveHtmlFile("public/index.html", res);
    });

    svr.Get("/login", [&](const httplib::Request&, httplib::Response& res) {
        serveHtmlFile("public/login.html", res);
    });
    svr.Get("/admin", [&](const httplib::Request&, httplib::Response& res) {
        serveHtmlFile("public/admin.html", res);
    });
    svr.Get("/manager", [&](const httplib::Request&, httplib::Response& res) {
        serveHtmlFile("public/manager.html", res);
    });

    // ---- ALL ROUTES GO HERE, BEFORE listen() ----

    svr.Post("/login", [&](const httplib::Request& req, httplib::Response& res) {
        auto body = json::parse(req.body);
        string username = body["username"];
        string password = body["password"];

        LoginResult result = userManager.login(username, password);

        json response;
        response["success"] = result.success;
        if (result.success) {
            response["userId"] = result.userId;
            response["role"] = result.role;
        }
        res.set_content(response.dump(), "application/json");
    });

    svr.Post("/register", [&](const httplib::Request& req, httplib::Response& res) {
        auto body = json::parse(req.body);
        bool ok = userManager.createUser(body["username"], body["password"], body["role"]);
        json response;
        response["success"] = ok;
        res.set_content(response.dump(), "application/json");
    });

    svr.Get("/products", [&](const httplib::Request&, httplib::Response& res) {
        json arr = json::array();
        for (auto& p : manager.getAllProducts()) {
            arr.push_back(json{
                {"id", p.getId()}, {"name", p.getName()}, {"brand", p.getBrand()},
                {"category", p.getCategory()}, {"price", p.getPrice()},
                {"quantity", p.getQuantity()}, {"expiryDate", p.getExpiryDate()},
                {"imageUrl", p.getImageUrl()}
            });
        }
        res.set_content(arr.dump(), "application/json");
    });

    svr.Post("/products", [&](const httplib::Request& req, httplib::Response& res) {
        auto body = json::parse(req.body);
        string imageUrl = body.contains("imageUrl") ? body["imageUrl"].get<string>() : "";
        manager.addProduct(body["name"], body["brand"], body["category"],
            body["price"], body["quantity"], body["expiryDate"], imageUrl);
        res.set_content("{\"status\":\"added\"}", "application/json");
    });

    svr.Put(R"(/products/(\d+))", [&](const httplib::Request& req, httplib::Response& res) {
        int id = stoi(req.matches[1]);
        auto body = json::parse(req.body);
        string imageUrl = body.contains("imageUrl") ? body["imageUrl"].get<string>() : "";
        bool ok = manager.updateProduct(id, body["name"], body["brand"], body["category"],
            body["price"], body["quantity"], body["expiryDate"], imageUrl);
        res.set_content(ok ? "{\"status\":\"updated\"}" : "{\"status\":\"not_found\"}", "application/json");
    });

    svr.Delete(R"(/products/(\d+))", [&](const httplib::Request& req, httplib::Response& res) {
        int id = stoi(req.matches[1]);
        bool ok = manager.deleteProduct(id);
        res.set_content(ok ? "{\"status\":\"deleted\"}" : "{\"status\":\"not_found\"}", "application/json");
    });
        // GET all managers
svr.Get("/managers", [&](const httplib::Request&, httplib::Response& res) {
    json arr = json::array();
    for (auto& u : userManager.getUsersByRole("Manager")) {
        arr.push_back(json{{"userId", u.userId}, {"username", u.username}, {"role", u.role}});
    }
    res.set_content(arr.dump(), "application/json");
});

// DELETE a manager
svr.Delete(R"(/managers/(\d+))", [&](const httplib::Request& req, httplib::Response& res) {
    int id = stoi(req.matches[1]);
    bool ok = userManager.deleteUser(id);
    res.set_content(ok ? "{\"status\":\"deleted\"}" : "{\"status\":\"not_found\"}", "application/json");
});

// REPORTS: simple counts for dashboard cards
svr.Get("/reports", [&](const httplib::Request&, httplib::Response& res) {
    json report;
    report["totalProducts"] = manager.getAllProducts().size();
    report["lowStockCount"] = manager.getLowStockProducts().size();
    report["totalManagers"] = userManager.getUsersByRole("Manager").size();
    report["totalCustomers"] = userManager.getUsersByRole("Customer").size();
    res.set_content(report.dump(), "application/json");
});

    // GET all customers
svr.Get("/customers", [&](const httplib::Request&, httplib::Response& res) {
    json arr = json::array();
    for (auto& c : customerManager.getAllCustomers()) {
        arr.push_back(json{
            {"customerId", c.customerId}, {"userId", c.userId},
            {"fullName", c.fullName}, {"phone", c.phone}, {"gender", c.gender}
        });
    }
    res.set_content(arr.dump(), "application/json");
});

// GET the customer profile that belongs to a given login (UserID).
// Used by the customer dashboard right after login, since the login
// response only contains userId/role, not the customer's own profile.
svr.Get(R"(/customers/by-user/(\d+))", [&](const httplib::Request& req, httplib::Response& res) {
    int userId = stoi(req.matches[1]);
    CustomerInfo c = customerManager.getCustomerByUserId(userId);
    if (c.customerId == 0) {
        res.status = 404;
        res.set_content("{\"error\":\"not_found\"}", "application/json");
        return;
    }
    json response;
    response["customerId"] = c.customerId;
    response["userId"] = c.userId;
    response["fullName"] = c.fullName;
    response["phone"] = c.phone;
    response["gender"] = c.gender;
    res.set_content(response.dump(), "application/json");
});

// POST add a customer (links to an existing UserID with role=Customer)
svr.Post("/customers", [&](const httplib::Request& req, httplib::Response& res) {
    auto body = json::parse(req.body);
    bool ok = customerManager.addCustomer(
        body["userId"], body["fullName"], body["phone"], body["gender"]
    );
    res.set_content(ok ? "{\"status\":\"added\"}" : "{\"status\":\"failed\"}", "application/json");
});

// PUT update a customer
svr.Put(R"(/customers/(\d+))", [&](const httplib::Request& req, httplib::Response& res) {
    int id = stoi(req.matches[1]);
    auto body = json::parse(req.body);
    bool ok = customerManager.updateCustomer(id, body["fullName"], body["phone"], body["gender"]);
    res.set_content(ok ? "{\"status\":\"updated\"}" : "{\"status\":\"not_found\"}", "application/json");
});

// DELETE a customer
svr.Delete(R"(/customers/(\d+))", [&](const httplib::Request& req, httplib::Response& res) {
    int id = stoi(req.matches[1]);
    bool ok = customerManager.deleteCustomer(id);
    res.set_content(ok ? "{\"status\":\"deleted\"}" : "{\"status\":\"not_found\"}", "application/json");
});

    // ---------- APPOINTMENTS ----------

// GET all appointments
svr.Get("/appointments", [&](const httplib::Request&, httplib::Response& res) {
    json arr = json::array();
    for (auto& a : appointmentManager.getAllAppointments()) {
        arr.push_back(json{
            {"appointmentId", a.appointmentId}, {"customerId", a.customerId},
            {"appointmentDate", a.appointmentDate}, {"status", a.status}
        });
    }
    res.set_content(arr.dump(), "application/json");
});

// GET appointments for one customer
svr.Get(R"(/appointments/customer/(\d+))", [&](const httplib::Request& req, httplib::Response& res) {
    int customerId = stoi(req.matches[1]);
    json arr = json::array();
    for (auto& a : appointmentManager.getAppointmentsByCustomer(customerId)) {
        arr.push_back(json{
            {"appointmentId", a.appointmentId}, {"customerId", a.customerId},
            {"appointmentDate", a.appointmentDate}, {"status", a.status}
        });
    }
    res.set_content(arr.dump(), "application/json");
});

// POST add appointment
svr.Post("/appointments", [&](const httplib::Request& req, httplib::Response& res) {
    auto body = json::parse(req.body);
    bool ok = appointmentManager.addAppointment(body["customerId"], body["appointmentDate"]);
    res.set_content(ok ? "{\"status\":\"added\"}" : "{\"status\":\"failed\"}", "application/json");
});

// PUT update status
svr.Put(R"(/appointments/(\d+))", [&](const httplib::Request& req, httplib::Response& res) {
    int id = stoi(req.matches[1]);
    auto body = json::parse(req.body);
    bool ok = appointmentManager.updateStatus(id, body["status"]);
    res.set_content(ok ? "{\"status\":\"updated\"}" : "{\"status\":\"not_found\"}", "application/json");
});

// DELETE appointment
svr.Delete(R"(/appointments/(\d+))", [&](const httplib::Request& req, httplib::Response& res) {
    int id = stoi(req.matches[1]);
    bool ok = appointmentManager.deleteAppointment(id);
    res.set_content(ok ? "{\"status\":\"deleted\"}" : "{\"status\":\"not_found\"}", "application/json");
});

// ---------- ORDERS ----------

// GET all orders
svr.Get("/orders", [&](const httplib::Request&, httplib::Response& res) {
    json arr = json::array();
    for (auto& o : orderManager.getAllOrders()) {
        arr.push_back(json{
            {"orderId", o.orderId}, {"customerId", o.customerId},
            {"orderDate", o.orderDate}, {"totalAmount", o.totalAmount},
            {"status", o.status}
        });
    }
    res.set_content(arr.dump(), "application/json");
});

// GET orders for one customer
svr.Get(R"(/orders/customer/(\d+))", [&](const httplib::Request& req, httplib::Response& res) {
    int customerId = stoi(req.matches[1]);
    json arr = json::array();
    for (auto& o : orderManager.getOrdersByCustomer(customerId)) {
        arr.push_back(json{
            {"orderId", o.orderId}, {"customerId", o.customerId},
            {"orderDate", o.orderDate}, {"totalAmount", o.totalAmount},
            {"status", o.status}
        });
    }
    res.set_content(arr.dump(), "application/json");
});

// POST create order (with items)
svr.Post("/orders", [&](const httplib::Request& req, httplib::Response& res) {
    auto body = json::parse(req.body);
    int customerId = body["customerId"];
    string orderDate = body["orderDate"];

    vector<OrderItemInput> items;
    for (auto& item : body["items"]) {
        OrderItemInput oi;
        oi.productId = item["productId"];
        oi.quantity = item["quantity"];
        oi.price = item["price"];
        items.push_back(oi);
    }

    int orderId = orderManager.createOrder(customerId, orderDate, items);

    json response;
    response["status"] = "created";
    response["orderId"] = orderId;
    res.set_content(response.dump(), "application/json");
});


    // PUT update order status
    svr.Put(R"(/orders/(\d+))", [&](const httplib::Request& req, httplib::Response& res) {
        int id = stoi(req.matches[1]);
        auto body = json::parse(req.body);
        bool ok = orderManager.updateOrderStatus(id, body["status"]);
        res.set_content(ok ? "{\"status\":\"updated\"}" : "{\"status\":\"not_found\"}", "application/json");
    });

    // GET user by username — lets manager look up userId right after /register
    svr.Get(R"(/users/by-username/(.+))", [&](const httplib::Request& req, httplib::Response& res) {
        string username = req.matches[1];
        UserInfo info = userManager.getUserByUsername(username);
        if (info.userId == 0) {
            res.status = 404;
            res.set_content("{\"error\":\"not_found\"}", "application/json");
            return;
        }
        json response;
        response["userId"]   = info.userId;
        response["username"] = info.username;
        response["role"]     = info.role;
        res.set_content(response.dump(), "application/json");
    });


    svr.Options(".*", [](const httplib::Request&, httplib::Response& res) {
        res.set_header("Access-Control-Allow-Origin", "*");
        res.set_header("Access-Control-Allow-Methods", "GET, POST, PUT, DELETE, OPTIONS");
        res.set_header("Access-Control-Allow-Headers", "Content-Type");
        res.status = 204;
    });

    // ---- CATEGORIES ----
    svr.Get("/categories", [&](const httplib::Request&, httplib::Response& res) {
        sqlite3* db; sqlite3_open("cosmetic.db", &db);
        json arr = json::array();
        sqlite3_stmt* stmt;
        sqlite3_prepare_v2(db, "SELECT CategoryID, CategoryName FROM Categories ORDER BY CategoryName;", -1, &stmt, nullptr);
        while (sqlite3_step(stmt) == SQLITE_ROW)
            arr.push_back(json{{"id", sqlite3_column_int(stmt,0)}, {"name", string((const char*)sqlite3_column_text(stmt,1))}});
        sqlite3_finalize(stmt); sqlite3_close(db);
        res.set_content(arr.dump(), "application/json");
    });

    svr.Post("/categories", [&](const httplib::Request& req, httplib::Response& res) {
        auto body = json::parse(req.body);
        string name = body["name"];
        sqlite3* db; sqlite3_open("cosmetic.db", &db);
        sqlite3_stmt* stmt;
        sqlite3_prepare_v2(db, "INSERT OR IGNORE INTO Categories (CategoryName) VALUES (?);", -1, &stmt, nullptr);
        sqlite3_bind_text(stmt, 1, name.c_str(), -1, SQLITE_TRANSIENT);
        bool ok = sqlite3_step(stmt) == SQLITE_DONE;
        sqlite3_finalize(stmt); sqlite3_close(db);
        res.set_content(ok ? "{\"status\":\"added\"}" : "{\"status\":\"exists\"}", "application/json");
    });

    svr.Put(R"(/categories/(\d+))", [&](const httplib::Request& req, httplib::Response& res) {
        int id = stoi(req.matches[1]);
        auto body = json::parse(req.body);
        string name = body["name"];
        sqlite3* db; sqlite3_open("cosmetic.db", &db);
        sqlite3_stmt* stmt;
        sqlite3_prepare_v2(db, "UPDATE Categories SET CategoryName=? WHERE CategoryID=?;", -1, &stmt, nullptr);
        sqlite3_bind_text(stmt, 1, name.c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_int(stmt, 2, id);
        bool ok = sqlite3_step(stmt) == SQLITE_DONE;
        sqlite3_finalize(stmt); sqlite3_close(db);
        res.set_content(ok ? "{\"status\":\"updated\"}" : "{\"status\":\"failed\"}", "application/json");
    });

    svr.Delete(R"(/categories/(\d+))", [&](const httplib::Request& req, httplib::Response& res) {
        int id = stoi(req.matches[1]);
        sqlite3* db; sqlite3_open("cosmetic.db", &db);
        sqlite3_stmt* stmt;
        sqlite3_prepare_v2(db, "DELETE FROM Categories WHERE CategoryID=?;", -1, &stmt, nullptr);
        sqlite3_bind_int(stmt, 1, id);
        bool ok = sqlite3_step(stmt) == SQLITE_DONE;
        sqlite3_finalize(stmt); sqlite3_close(db);
        res.set_content(ok ? "{\"status\":\"deleted\"}" : "{\"status\":\"failed\"}", "application/json");
    });

    // ---- ACTIVITY LOGS ----
    svr.Get("/logs", [&](const httplib::Request& req, httplib::Response& res) {
        sqlite3* db; sqlite3_open("cosmetic.db", &db);
        json arr = json::array();
        sqlite3_stmt* stmt;
        sqlite3_prepare_v2(db, "SELECT LogID,UserID,Username,Action,Detail,LogTime FROM ActivityLogs ORDER BY LogID DESC LIMIT 200;", -1, &stmt, nullptr);
        while (sqlite3_step(stmt) == SQLITE_ROW) {
            const char* detail = (const char*)sqlite3_column_text(stmt, 4);
            arr.push_back(json{
                {"logId", sqlite3_column_int(stmt,0)},
                {"userId", sqlite3_column_int(stmt,1)},
                {"username", string((const char*)sqlite3_column_text(stmt,2))},
                {"action", string((const char*)sqlite3_column_text(stmt,3))},
                {"detail", detail ? string(detail) : ""},
                {"logTime", string((const char*)sqlite3_column_text(stmt,5))}
            });
        }
        sqlite3_finalize(stmt); sqlite3_close(db);
        res.set_content(arr.dump(), "application/json");
    });

    svr.Post("/logs", [&](const httplib::Request& req, httplib::Response& res) {
        auto body = json::parse(req.body);
        string username = body["username"];
        string action   = body["action"];
        string detail   = body.contains("detail") ? body["detail"].get<string>() : "";
        int userId      = body.contains("userId") ? (int)body["userId"] : 0;
        sqlite3* db; sqlite3_open("cosmetic.db", &db);
        sqlite3_stmt* stmt;
        sqlite3_prepare_v2(db, "INSERT INTO ActivityLogs (UserID,Username,Action,Detail) VALUES (?,?,?,?);", -1, &stmt, nullptr);
        sqlite3_bind_int(stmt, 1, userId);
        sqlite3_bind_text(stmt, 2, username.c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_text(stmt, 3, action.c_str(),   -1, SQLITE_TRANSIENT);
        sqlite3_bind_text(stmt, 4, detail.c_str(),   -1, SQLITE_TRANSIENT);
        sqlite3_step(stmt);
        sqlite3_finalize(stmt); sqlite3_close(db);
        res.set_content("{\"status\":\"logged\"}", "application/json");
    });

    // ---- ANALYTICS ----
    svr.Get("/analytics", [&](const httplib::Request&, httplib::Response& res) {
        sqlite3* db; sqlite3_open("cosmetic.db", &db);
        json report;

        // Total revenue all time
        sqlite3_stmt* stmt;
        sqlite3_prepare_v2(db, "SELECT COALESCE(SUM(TotalAmount),0) FROM Orders WHERE Status != 'Cancelled';", -1, &stmt, nullptr);
        sqlite3_step(stmt);
        report["totalRevenue"] = sqlite3_column_double(stmt, 0);
        sqlite3_finalize(stmt);

        // Revenue this month
        sqlite3_prepare_v2(db, "SELECT COALESCE(SUM(TotalAmount),0) FROM Orders WHERE Status != 'Cancelled' AND strftime('%Y-%m', OrderDate) = strftime('%Y-%m','now');", -1, &stmt, nullptr);
        sqlite3_step(stmt);
        report["monthRevenue"] = sqlite3_column_double(stmt, 0);
        sqlite3_finalize(stmt);

        // Total orders
        sqlite3_prepare_v2(db, "SELECT COUNT(*) FROM Orders;", -1, &stmt, nullptr);
        sqlite3_step(stmt);
        report["totalOrders"] = sqlite3_column_int(stmt, 0);
        sqlite3_finalize(stmt);

        // Best selling products (top 5 by qty sold)
        sqlite3_prepare_v2(db, "SELECT p.ProductName, p.Brand, SUM(oi.Quantity) as TotalSold FROM OrderItems oi JOIN Products p ON oi.ProductID=p.ProductID GROUP BY oi.ProductID ORDER BY TotalSold DESC LIMIT 5;", -1, &stmt, nullptr);
        json bestSelling = json::array();
        while (sqlite3_step(stmt) == SQLITE_ROW)
            bestSelling.push_back(json{{"name", string((const char*)sqlite3_column_text(stmt,0))}, {"brand", string((const char*)sqlite3_column_text(stmt,1))}, {"totalSold", sqlite3_column_int(stmt,2)}});
        sqlite3_finalize(stmt);
        report["bestSelling"] = bestSelling;

        // Most active customers (top 5 by order count)
        sqlite3_prepare_v2(db, "SELECT c.FullName, COUNT(o.OrderID) as OrderCount, COALESCE(SUM(o.TotalAmount),0) as Spent FROM Orders o JOIN Customers c ON o.CustomerID=c.CustomerID GROUP BY o.CustomerID ORDER BY OrderCount DESC LIMIT 5;", -1, &stmt, nullptr);
        json topCustomers = json::array();
        while (sqlite3_step(stmt) == SQLITE_ROW)
            topCustomers.push_back(json{{"name", string((const char*)sqlite3_column_text(stmt,0))}, {"orderCount", sqlite3_column_int(stmt,1)}, {"spent", sqlite3_column_double(stmt,2)}});
        sqlite3_finalize(stmt);
        report["topCustomers"] = topCustomers;

        // Orders per day last 7 days
        sqlite3_prepare_v2(db, "SELECT OrderDate, COUNT(*) as Count, COALESCE(SUM(TotalAmount),0) as Revenue FROM Orders WHERE OrderDate >= date('now','-6 days') GROUP BY OrderDate ORDER BY OrderDate;", -1, &stmt, nullptr);
        json dailyOrders = json::array();
        while (sqlite3_step(stmt) == SQLITE_ROW)
            dailyOrders.push_back(json{{"date", string((const char*)sqlite3_column_text(stmt,0))}, {"count", sqlite3_column_int(stmt,1)}, {"revenue", sqlite3_column_double(stmt,2)}});
        sqlite3_finalize(stmt);
        report["dailyOrders"] = dailyOrders;

        sqlite3_close(db);
        res.set_content(report.dump(), "application/json");
    });

    // ---- SALES SUMMARY (monthly within a year + yearly totals) ----
    // GET /analytics/sales-summary?year=2026
    // Returns:
    //   "year"        -> the year these monthly totals belong to
    //   "monthly"     -> 12 entries (Jan..Dec) with revenue + order count for that year
    //   "yearly"      -> one entry per year that has any orders at all, oldest first
    //   "availableYears" -> distinct years present in the Orders table (for the dropdown)
    svr.Get("/analytics/sales-summary", [&](const httplib::Request& req, httplib::Response& res) {
        sqlite3* db; sqlite3_open("cosmetic.db", &db);
        json report;

        // Which year to break down by month. Defaults to the current year
        // if the client didn't pass ?year=...
        string year = req.has_param("year") ? req.get_param_value("year") : "";
        if (year.empty()) {
            sqlite3_stmt* yStmt;
            sqlite3_prepare_v2(db, "SELECT strftime('%Y','now');", -1, &yStmt, nullptr);
            sqlite3_step(yStmt);
            year = string((const char*)sqlite3_column_text(yStmt, 0));
            sqlite3_finalize(yStmt);
        }
        report["year"] = year;

        // Monthly totals for the requested year. We query actual rows first,
        // then fill any month with no orders as 0 below, so the chart always
        // shows all 12 months even when some have no sales.
        sqlite3_stmt* stmt;
        sqlite3_prepare_v2(db,
            "SELECT strftime('%m', OrderDate) as Month, "
            "       COALESCE(SUM(TotalAmount),0) as Revenue, "
            "       COUNT(*) as OrderCount "
            "FROM Orders "
            "WHERE Status != 'Cancelled' AND strftime('%Y', OrderDate) = ? "
            "GROUP BY Month;", -1, &stmt, nullptr);
        sqlite3_bind_text(stmt, 1, year.c_str(), -1, SQLITE_TRANSIENT);

        double monthRevenue[12] = {0};
        int monthCount[12] = {0};
        while (sqlite3_step(stmt) == SQLITE_ROW) {
            string m = string((const char*)sqlite3_column_text(stmt, 0));
            int idx = stoi(m) - 1; // "01".."12" -> 0..11
            if (idx >= 0 && idx < 12) {
                monthRevenue[idx] = sqlite3_column_double(stmt, 1);
                monthCount[idx]   = sqlite3_column_int(stmt, 2);
            }
        }
        sqlite3_finalize(stmt);

        static const char* monthNames[12] = {
            "Jan","Feb","Mar","Apr","May","Jun","Jul","Aug","Sep","Oct","Nov","Dec"
        };
        json monthly = json::array();
        for (int i = 0; i < 12; i++) {
            monthly.push_back(json{
                {"month", monthNames[i]},
                {"monthNumber", i + 1},
                {"revenue", monthRevenue[i]},
                {"orderCount", monthCount[i]}
            });
        }
        report["monthly"] = monthly;

        // Yearly totals across every year that has at least one order.
        sqlite3_prepare_v2(db,
            "SELECT strftime('%Y', OrderDate) as Yr, "
            "       COALESCE(SUM(TotalAmount),0) as Revenue, "
            "       COUNT(*) as OrderCount "
            "FROM Orders "
            "WHERE Status != 'Cancelled' "
            "GROUP BY Yr ORDER BY Yr;", -1, &stmt, nullptr);

        json yearly = json::array();
        json availableYears = json::array();
        while (sqlite3_step(stmt) == SQLITE_ROW) {
            string yr = string((const char*)sqlite3_column_text(stmt, 0));
            yearly.push_back(json{
                {"year", yr},
                {"revenue", sqlite3_column_double(stmt, 1)},
                {"orderCount", sqlite3_column_int(stmt, 2)}
            });
            availableYears.push_back(yr);
        }
        sqlite3_finalize(stmt);
        report["yearly"] = yearly;
        report["availableYears"] = availableYears;

        sqlite3_close(db);
        res.set_content(report.dump(), "application/json");
    });

    // ---- CSV EXPORTS ----
    svr.Get("/export/orders", [&](const httplib::Request&, httplib::Response& res) {
        sqlite3* db; sqlite3_open("cosmetic.db", &db);
        string csv = "OrderID,CustomerName,OrderDate,TotalAmount,Status\r\n";
        sqlite3_stmt* stmt;
        sqlite3_prepare_v2(db, "SELECT o.OrderID, c.FullName, o.OrderDate, o.TotalAmount, o.Status FROM Orders o LEFT JOIN Customers c ON o.CustomerID=c.CustomerID ORDER BY o.OrderID;", -1, &stmt, nullptr);
        while (sqlite3_step(stmt) == SQLITE_ROW) {
            const char* name = (const char*)sqlite3_column_text(stmt,1);
            const char* status = (const char*)sqlite3_column_text(stmt,4);
            csv += to_string(sqlite3_column_int(stmt,0)) + ",";
            csv += string(name ? name : "") + ",";
            csv += string((const char*)sqlite3_column_text(stmt,2)) + ",";
            csv += to_string(sqlite3_column_double(stmt,3)) + ",";
            csv += string(status ? status : "") + "\r\n";
        }
        sqlite3_finalize(stmt); sqlite3_close(db);
        res.set_header("Content-Disposition", "attachment; filename=orders.csv");
        res.set_content(csv, "text/csv");
    });

    svr.Get("/export/customers", [&](const httplib::Request&, httplib::Response& res) {
        sqlite3* db; sqlite3_open("cosmetic.db", &db);
        string csv = "CustomerID,FullName,Phone,Gender,Username\r\n";
        sqlite3_stmt* stmt;
        sqlite3_prepare_v2(db, "SELECT c.CustomerID,c.FullName,c.Phone,c.Gender,u.Username FROM Customers c JOIN Users u ON c.UserID=u.UserID ORDER BY c.CustomerID;", -1, &stmt, nullptr);
        while (sqlite3_step(stmt) == SQLITE_ROW) {
            auto col = [&](int i) -> string {
                const char* v = (const char*)sqlite3_column_text(stmt,i);
                return v ? v : "";
            };
            csv += col(0)+","+col(1)+","+col(2)+","+col(3)+","+col(4)+"\r\n";
        }
        sqlite3_finalize(stmt); sqlite3_close(db);
        res.set_header("Content-Disposition", "attachment; filename=customers.csv");
        res.set_content(csv, "text/csv");
    });

    // ---- listen() MUST be the very last line ----
    cout << "Server running at http://localhost:8080" << endl;
    svr.listen("0.0.0.0", 8080);
}