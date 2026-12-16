#include "AccountManager.h"
#include "database.h"
#include <filesystem>

AccountManager::AccountManager() : account_river("account_contents_file"), account_pos("account_pos"),
                                   account_num(0) {
    if (!std::filesystem::exists("account_contents_file")) {
        account_river.initialise();
        account_river.write_info(0, 1);
        UserAdd("root", "sjtu", 7, "root");
    }
    login_stack.clear();
}
int AccountManager::GetAccount(std::string userId) {
    std::vector<int> res = account_pos.find(userId);
    if (res.empty()) {
        return -1;
    } else {
        return res[0];
    }
}

bool AccountManager::Login(std::string userId, std::string password, bool isPrivilegeBigger) {
    int pos = GetAccount(userId);
    if (pos == -1) {
        return false;
    }
    Account now;
    account_river.read(now, pos);
    if (!isPrivilegeBigger && password != now.password) {
        return false;
    }
    LoginStatus tmp;
    tmp.privilege = now.privilege;
    tmp.selectbook = -1;
    std::strcpy(tmp.userId, now.userId);
    login_stack.push_back(tmp);
    account_river.update(now, pos);
    return true;
}
bool AccountManager::Logout() {
    if (login_stack.empty()) {
        return false;
    }
    std::string userId = login_stack[login_stack.size() - 1].userId;
    int pos = GetAccount(userId);
    Account now;
    account_river.read(now, pos);
    account_river.update(now, pos);
    login_stack.pop_back();
    return true;
}
bool AccountManager::UserAdd(std::string userId, std::string password, int privilege, std::string userName) {
    int pos = GetAccount(userId);
    if (pos != -1) {
        return false;
    }
    Account new_account;
    std::strcpy(new_account.password, password.c_str());
    std::strcpy(new_account.userName, userName.c_str());
    std::strcpy(new_account.userId, userId.c_str());
    new_account.privilege = privilege;
    int new_pos = account_river.write(new_account);
    account_pos.insert(userId, new_pos);
    return true;
}
bool AccountManager::ChangePassword(std::string userId, std::string currentPassword, std::string newPassword, bool isPrivilegeSeven) {
    int pos = GetAccount(userId);
    if (pos == -1) {
        return false;
    }
    Account now;
    account_river.read(now, pos);
    if (!isPrivilegeSeven && currentPassword != now.password) {
        return false;
    }
    std::strcpy(now.password, newPassword.c_str());
    account_river.update(now, pos);
    return true;
}
bool AccountManager::UserDelete(std::string userId) {
    int pos = GetAccount(userId);
    if (pos == -1) {
        return false;
    }
    Account now;
    account_river.read(now, pos);
    for (auto x : login_stack) {
        if (userId == x.userId) {
            return false;
        }
    }
    account_pos.erase(userId, pos);
    return true;
}
int AccountManager::getCurrentPrivilege() {
    if (login_stack.empty()) {
        return -1;
    }
    return login_stack[login_stack.size() - 1].privilege;
}
int AccountManager::getCurrentSelectBook() {
    if (login_stack.empty()) {
        return -2;
    }
    return login_stack[login_stack.size() - 1].selectbook;
}
int AccountManager::getTargetPrivilege(std::string userId) {
    int pos = GetAccount(userId);
    if (pos == -1) {
        return -1;
    }
    Account now;
    account_river.read(now, pos);
    return now.privilege;
}
void AccountManager::selectBook(int book_pos) {
    login_stack[login_stack.size() - 1].selectbook = book_pos;
}