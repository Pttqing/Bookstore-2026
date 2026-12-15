#include "AccountManager.h"

AccountManager::AccountManager() {
    
}

void AccountManager::Login(std::string userId, std::string password, bool isPrivilegeBigger);
void AccountManager::Logout();
void AccountManager::UserAdd(std::string userId, std::string password, int privilege, std::string userName);
void AccountManager::ChangePassword(std::string userId, std::string currentPassword, std::string newPassword, bool isPrivilegeSeven);
void AccountManager::UserDelete(std::string userId);