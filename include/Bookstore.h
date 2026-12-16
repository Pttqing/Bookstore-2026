#ifndef BOOKSTORE_BOOKSTORE_HPP
#define BOOKSTORE_BOOKSTORE_HPP

#include "BookManager.h"
#include "AccountManager.h"
#include "LogManager.h"
#include <vector>

struct invalid {};
struct End{};

class Bookstore {
private:
    BookManager bookmanager;
    AccountManager accountmanager;
    LogManager logmanager;
    std::string runline(std::string s);
    //[UserID], [Password], [CurrentPassword], [NewPassword]合法字符集：数字，字母，下划线；最大长度：30。
    bool IsUserInfoValid_1(std::string s);
    //[Username]合法字符集：除不可见字符以外 ASCII 字符；最大长度：30。
    bool IsUserInfoValid_2(std::string s);
    //[Privilege]合法字符集：数字；最大长度：1。
    bool IsUserInfoValid_3(std::string s);

    //[ISBN]合法字符集：除不可见字符以外 ASCII 字符；最大长度：20；
    bool IsBookInfoValid_1(std::string s);
    //[BookName], [Author]，[Keyword]合法字符集：除不可见字符和英文双引号以外 ASCII 字符；最大长度：60。
    bool IsBookInfoValid_2(std::string s);
    //[Quantity]合法字符集：数字；最大长度：10；特殊说明：数值不超过 2'147'483'647。
    bool IsBookInfoValid_3(std::string s);
    //[Price], [TotalCost]：合法字符集：数字和 .；最大长度：13；
    //合法的输入格式为整数，或带一位或两位小数的十进制数，两种写法的整数部分都必须至少有一位数字；
    bool IsBookInfoValid_4(std::string s);
    //[Count]：合法字符集：数字；最大长度：10；特殊说明：数值不超过 2'147'483'647。
    bool IslogInfoValid(std::string s);
    //不重复信息段，每段信息长度至少为 1
    bool IsmodifyKeyValid(std::string s);
    long long Tolong(std::string s);
    double Todouble(std::string s);
    std::string Changetostring(double t);
public:
    Bookstore();
    void run();
    //...
};


#endif