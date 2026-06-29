#ifndef USER_MANAGER_H
#define USER_MANAGER_H

#include <string>
#include <vector>
using namespace std;

struct LoginResult {
    bool success;
    int userId;
    string role;
};

struct UserInfo {
    int userId;
    string username;
    string role;
};

class UserManager {
public:
    LoginResult login(string username, string password);
    bool createUser(string username, string password, string role);
    vector<UserInfo> getUsersByRole(string role);
    bool deleteUser(int userId);
    UserInfo getUserByUsername(string username);
};

#endif
