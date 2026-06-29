#ifndef ORDER_MANAGER_H
#define ORDER_MANAGER_H

#include <string>
#include <vector>
using namespace std;

struct OrderItemInput {
    int productId;
    int quantity;
    double price;
};

struct OrderInfo {
    int orderId;
    int customerId;
    string orderDate;
    double totalAmount;
    string status;
};

class OrderManager {
public:
    int createOrder(int customerId, string orderDate, vector<OrderItemInput> items);
    vector<OrderInfo> getAllOrders();
    vector<OrderInfo> getOrdersByCustomer(int customerId);
    bool updateOrderStatus(int orderId, string status);
};

#endif
