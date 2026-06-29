// ProductManager.h
#ifndef PRODUCT_MANAGER_H
#define PRODUCT_MANAGER_H

#include "Product.h"
#include <vector>
#include <string>
using namespace std;

// ProductManager now talks directly to the SQLite database (cosmetic.db)
// instead of a text file. This keeps it consistent with every other
// manager class (UserManager, CustomerManager, OrderManager, AppointmentManager)
// and fixes the bug where stock updates from orders never affected the
// products customers/admin actually saw.
class ProductManager {
public:
    ProductManager(); // kept for compatibility, does nothing important now

    // Core operations
    bool addProduct(string name, string brand, string category,
                     double price, int quantity, string expiryDate, string imageUrl = "");
    bool deleteProduct(int id);
    bool updateProduct(int id, string name, string brand, string category,
                        double price, int quantity, string expiryDate, string imageUrl = "");

    Product* findProductById(int id);          // returns nullptr-safe heap copy (caller deletes) — see .cpp
    vector<Product> searchByName(string keyword);
    vector<Product> getAllProducts() const;
    vector<Product> getLowStockProducts(int threshold = 5) const;
};

#endif