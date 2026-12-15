#ifndef BOOKSTORE_ACCOUNTMANAGER_HPP
#define BOOKSTORE_ACCOUNTMANAGER_HPP

#include "MemoryRiver.hpp"
#include "database.h"
#include <string>
#include <vector>
const int MAXSIZE = 30;
struct Account {
    char password[MAXSIZE + 1], userName[MAXSIZE + 1], userId[MAXSIZE + 1];
    int privilege = 0;
};

struct LoginStatus {
    char userId[MAXSIZE + 1];
    int privilege;
    int selectbook = -1;
};

class AccountManager {
private:
    MemoryRiver<Account, 1> account_river;
    DataBase account_pos;
    int account_num;
    std::vector<LoginStatus> login_stack;
    int GetAccount(std::string userId);
public:
    AccountManager();
    void Login(std::string userId, std::string password, bool isPrivilegeBigger);
    void Logout();
    void UserAdd(std::string userId, std::string password, int privilege, std::string userName);
    void ChangePassword(std::string userId, std::string currentPassword, std::string newPassword, bool isPrivilegeSeven);
    void UserDelete(std::string userId);
};

#endif