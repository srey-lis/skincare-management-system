#include "Product.h"

// Default constructor
Product::Product() {
    id = 0;
    name = "";
    brand = "";
    category = "";
    price = 0.0;
    quantity = 0;
    expiryDate = "";
    imageUrl = "";
}

// Parameterized constructor
Product::Product(int id, string name, string brand, string category,
                  double price, int quantity, string expiryDate, string imageUrl) {
    this->id = id;
    this->name = name;
    this->brand = brand;
    this->category = category;
    this->price = price;
    this->quantity = quantity;
    this->expiryDate = expiryDate;
    this->imageUrl = imageUrl;
}

// Getters
int Product::getId() const { return id; }
string Product::getName() const { return name; }
string Product::getBrand() const { return brand; }
string Product::getCategory() const { return category; }
double Product::getPrice() const { return price; }
int Product::getQuantity() const { return quantity; }
string Product::getExpiryDate() const { return expiryDate; }
string Product::getImageUrl() const { return imageUrl; }

// Setters
void Product::setName(string name) { this->name = name; }
void Product::setBrand(string brand) { this->brand = brand; }
void Product::setCategory(string category) { this->category = category; }
void Product::setPrice(double price) { this->price = price; }
void Product::setQuantity(int quantity) { this->quantity = quantity; }
void Product::setExpiryDate(string expiryDate) { this->expiryDate = expiryDate; }
void Product::setImageUrl(string imageUrl) { this->imageUrl = imageUrl; }

// Utility
bool Product::isLowStock(int threshold) const {
    return quantity <= threshold;
}