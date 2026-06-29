#ifndef CUSTOMER_MANAGER_H
#define CUSTOMER_MANAGER_H

#include <string>
#include <vector>
using namespace std;

struct CustomerInfo {
    int customerId;
    int userId;
    string fullName;
    string phone;
    string gender;
};

class CustomerManager {
public:
    bool addCustomer(int userId, string fullName, string phone, string gender);
    bool updateCustomer(int customerId, string fullName, string phone, string gender);
    bool deleteCustomer(int customerId);
    vector<CustomerInfo> getAllCustomers();
    CustomerInfo getCustomerByUserId(int userId);
};

#endif