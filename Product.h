#ifndef PRODUCT_H
#define PRODUCT_H

#include <string>
using namespace std;

class Product {
private:
    int id;
    string name;
    string brand;
    string category;
    double price;
    int quantity;
    string expiryDate;
    string imageUrl;

public:
    // Constructors
    Product();
    Product(int id, string name, string brand, string category,
            double price, int quantity, string expiryDate, string imageUrl = "");

    // Getters
    int getId() const;
    string getName() const;
    string getBrand() const;
    string getCategory() const;
    double getPrice() const;
    int getQuantity() const;
    string getExpiryDate() const;
    string getImageUrl() const;

    // Setters
    void setName(string name);
    void setBrand(string brand);
    void setCategory(string category);
    void setPrice(double price);
    void setQuantity(int quantity);
    void setExpiryDate(string expiryDate);
    void setImageUrl(string imageUrl);

    // Utility
    bool isLowStock(int threshold = 5) const;
};

#endif