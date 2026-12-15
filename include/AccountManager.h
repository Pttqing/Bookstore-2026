#ifndef BOOKSTORE_ACCOUNTMANAGER_HPP
#define BOOKSTORE_ACCOUNTMANAGER_HPP

#include <string>

struct Account {
    std::string userId, password, userName;
    int privilege = 0;
};

class AccountManager {
private:
    AccountManager();
public:
    void Login(std::string userId, std::string password, bool isPrivilegeBigger);
    void Logout();
    void UserAdd(std::string userId, std::string password, int privilege, std::string userName);
    void ChangePassword(std::string userId, std::string currentPassword, std::string newPassword, bool isPrivilegeSeven);
    void UserDelete(std::string userId);
};

#endif