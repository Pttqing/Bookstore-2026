#include "Bookstore.h"
#include "AccountManager.h"
#include "BookManager.h"
#include <cctype>
#include <string>
#include <iostream>
#include <vector>
#include <unordered_map>

Bookstore::Bookstore() : accountmanager(), bookmanager(), logmanager() {

}
std::string Bookstore::Changetostring(double t) {
    long long x = (long long)(t * 100 + 0.5);
    long long intpart = x / 100;
    long long smallpart = x % 100;
    std::string smallstr = std::to_string(smallpart);
    if (smallstr.size() < 2) {
        smallstr = "0" + smallstr;
    }
    return std::to_string(intpart) + "." + smallstr;
}
bool Bookstore::IslogInfoValid(std::string s) {
    return IsBookInfoValid_3(s);
}
bool Bookstore::IsUserInfoValid_1(std::string s) {
    if (s.size() > 30) {
        return false;
    }
    for (auto x : s) {
        if (!(x >= '0' && x <= '9') && !(x >= 'a' && x <= 'z') && !(x >= 'A' && x <= 'Z') && !(x == '_')) {
            return false;
        }
    }
    return true;
}
bool Bookstore::IsUserInfoValid_2(std::string s) {
    if (s.size() > 30) {
        return false;
    }
    for (auto x : s) {
        if (!std::isprint(x)) {
            return false;
        }
    }
    return true;
}
bool Bookstore::IsUserInfoValid_3(std::string s) {
    return !(s.size() > 1 || (s.size() == 1 && !(s[0] <= '9' && s[0] >= '0')));
}
bool Bookstore::IsBookInfoValid_1(std::string s) {
    if (s.size() > 20) {
        return false;
    }
    for (auto x : s) {
        if (!std::isprint(x)) {
            return false;
        }
    }
    // std::cout << "isbnok\n";
    return true;
}
bool Bookstore::IsBookInfoValid_2(std::string s) {
    if (s.size() > 60) {
        return false;
    }
    for (auto x : s) {
        if (!std::isprint(x) || x == '\"') {
            // std::cout << s << " " << x << "\n";
            return false;
        }
    }
    // std::cout << "otherok\n";
    return true;
}
//[Quantity]合法字符集：数字；最大长度：10；特殊说明：数值不超过 2'147'483'647。
bool Bookstore::IsBookInfoValid_3(std::string s) {
    if (s.size() > 10) {
        return false;
    }
    long long res = 0;
    for (auto x : s) {
        if (!(x >= '0' && x <= '9')) {
            return false;
        }
        res = res * 10 + x - '0';
    }
    if (res > 2147483647) {
        return false;
    }
    return true;
}
    //[Price], [TotalCost]：合法字符集：数字和 .；最大长度：13；
    //合法的输入格式为整数，或带一位或两位小数的十进制数，两种写法的整数部分都必须至少有一位数字；
bool Bookstore::IsBookInfoValid_4(std::string s) {
    if (s.size() > 13) {
        return false;
    }
    int pos = -1;
    for (int i = 0; i < s.size(); i++) {
        if (!(s[i] >= '0' && s[i] <= '9') && s[i] != '.') {
            return false;
        }
        if (s[i] =='.') {
            if (pos == -1) {
                pos = i;
            } else {
                return false;
            }
        }
    }
    if (pos == -1) {
        return true;
    }
    if (pos == 0 || pos == (int)s.size() - 1 || (int)s.size() - pos - 1 > 2) {
        return false;
    }
    return true;
}
long long Bookstore::Tolong(std::string s) {
    long long res = 0;
    for (int i = 0; i < s.size(); i++) {
        res = res * 10 + s[i] - '0';
    }
    return res;
}
double Bookstore::Todouble(std::string s){
    double res = 0;
    int dotflag = 0;
    for (int i = 0; i < s.size(); i++) {
        if (s[i] == '.') {
            dotflag = 1;
            continue;
        }
        res = res * 10 + s[i] - '0';
        dotflag *= 10;
    }
    if (dotflag == 0) {
        return res;
    }
    res /= dotflag;
    return res;
}
bool Bookstore::IsmodifyKeyValid(std::string s) {
    s += "|";
    std::string tmp = "";
    std::unordered_map<std::string, bool> vis;
    vis.clear();
    for (int i = 0; i < s.size(); i++) {
        if (s[i] == '|') {
            if (tmp == "") {
                return false;
            }
            // std::cout << tmp << " : is?\n";
            if (vis.find(tmp) != vis.end()) {
                return false;
            }
            vis[tmp] = 1;
            tmp = "";
        } else {
            tmp.push_back(s[i]);
        }
    }
    return true;
}
std::string Bookstore::runline(std::string s) {
    std::vector<std::string> tokens;
    std::string tmp = "";
    for (int i = 0; i < s.size(); i++) {
        if (s[i] == ' ' && tmp != "") {
            tokens.push_back(tmp);
            tmp = "";
        }
        if (s[i] != ' ') {
            tmp.push_back(s[i]);
        }
    }
    if (tmp != "") {
        tokens.push_back(tmp);
    }
    if (tokens.empty()) {
        return "";
    }
    if (tokens[0] == "quit" || tokens[0] == "exit") {
        if (tokens.size() != 1) {
            throw invalid{};
        } else {
            throw End{};
        }
    } else if (tokens[0] == "su") {
        if (tokens.size() != 2 && tokens.size() != 3) {
            throw invalid{};
        }
        if (tokens.size() == 3) {
            if (!IsUserInfoValid_1(tokens[1]) || !IsUserInfoValid_1(tokens[2])) {
                throw invalid{};
            }
            if (!accountmanager.Login(tokens[1], tokens[2], 0)) {
                throw invalid{};
            }
            return "";
        } else {
            if (!IsUserInfoValid_1(tokens[1])) {
                throw invalid{};
            }
            if (accountmanager.getCurrentPrivilege() <= accountmanager.getTargetPrivilege(tokens[1])) {
                throw invalid{};
            }
            if (!accountmanager.Login(tokens[1], "", 1)) {
                throw invalid{};
            }
            return "";
        }
    } else if (tokens[0] == "logout") {
        if (tokens.size() > 1) {
            throw invalid{};
        }
        if (accountmanager.getCurrentPrivilege() < 1) {
            throw invalid{};
        }
        if (!accountmanager.Logout()) {
            throw invalid{};
        }
        return "";
    } else if (tokens[0] == "register") {
        if (tokens.size() != 4) {
            throw invalid{};
        }
        if (!IsUserInfoValid_1(tokens[1]) || !IsUserInfoValid_1(tokens[2]) || !IsUserInfoValid_2(tokens[3])) {
            throw invalid{};
        }
        if(!accountmanager.UserAdd(tokens[1], tokens[2], 1, tokens[3])) {
            throw invalid{};
        }
        return "";
    } else if (tokens[0] == "passwd") {
        if (tokens.size() != 3 && tokens.size() != 4) {
            throw invalid{};
        }
        if (accountmanager.getCurrentPrivilege() < 1) {
            throw invalid{};
        }
        if (tokens.size() == 4) {
            for (int i = 1; i <= 3; i++) {
                if (!IsUserInfoValid_1(tokens[i])) {
                    throw invalid{};
                }
            }
            if (!accountmanager.ChangePassword(tokens[1], tokens[2], tokens[3], 0)) {
                throw invalid{};
            }
            return "";
        } else {
            if (accountmanager.getCurrentPrivilege() != 7) {
                throw invalid{};
            }
            if (!IsUserInfoValid_1(tokens[1]) || !IsUserInfoValid_1(tokens[2])) {
                throw invalid{};
            }
            if (!accountmanager.ChangePassword(tokens[1], "", tokens[2], 1)) {
                throw invalid{};
            }
            return "";
        }
    } else if (tokens[0] == "useradd") {
        if (tokens.size() != 5) {
            throw invalid{};
        }
        if (!IsUserInfoValid_1(tokens[1]) || !IsUserInfoValid_1(tokens[2]) || !IsUserInfoValid_3(tokens[3]) || !IsUserInfoValid_2(tokens[4])) {
            throw invalid{};
        }
        if (accountmanager.getCurrentPrivilege() < 3 || accountmanager.getCurrentPrivilege() <= tokens[3][0] - '0') {
            throw invalid{};
        }
        if (tokens[3][0] - '0' != 1 && tokens[3][0] - '0' != 3 && tokens[3][0] - '0' != 7) {
            throw invalid{};
        }
        if (!accountmanager.UserAdd(tokens[1], tokens[2], tokens[3][0] - '0', tokens[4])) {
            throw invalid{};
        }
        return "";
    } else if (tokens[0] == "delete") {
        if (tokens.size() != 2) {
            throw invalid{};
        }
        if (accountmanager.getCurrentPrivilege() < 7) {
            throw invalid{};
        }
        if (!IsUserInfoValid_1(tokens[1])) {
            throw invalid{};
        }
        if (!accountmanager.UserDelete(tokens[1])) {
            throw invalid{};
        }
        return "";
    } else if (tokens.size() >= 2 && tokens[0] == "show" && tokens[1] == "finance") {
        if (accountmanager.getCurrentPrivilege() < 7) {
            throw invalid{};
        }
        if (tokens.size() != 2 && tokens.size() != 3) {
            throw invalid{};
        }
        int count;
        if (tokens.size() == 2) {
            count = logmanager.getFinanceSize();
        } else {
            if (!IslogInfoValid(tokens[2])) {
                throw invalid{};
            }
            count = Tolong(tokens[2]);
        }
        if (count > logmanager.getFinanceSize()) {
            throw invalid{};
        }
        if (count == 0) {
            return "\n";
        }
        std::pair<double, double> financeinout = logmanager.ShowFinance(count);
        std::string res = "+ ";
        res += Changetostring(financeinout.first);
        res += " - ";
        res += Changetostring(financeinout.second);
        res.push_back('\n');
        return res;
    }else if (tokens[0] == "show") {
        if (tokens.size() != 2 && tokens.size() != 1) {
            throw invalid{};
        }
        if (accountmanager.getCurrentPrivilege() < 1) {
            throw invalid{};
        }
        std::string isbn = "", bookname = "", author = "", keyword = "";
        std::vector<int> res_book;
        if (tokens.size() == 1) {
            res_book = bookmanager.SearchBook(isbn, bookname, author, keyword);
        } else {
            if (tokens[1].substr(0, 6) == "-ISBN=") {
                isbn = tokens[1].substr(6, tokens[1].size() - 6);
                if (isbn == "") {
                    throw invalid{};
                }
            } else if (tokens[1].substr(0, 7) == "-name=\"" && tokens[1][tokens[1].size() - 1] == '\"') {
                bookname = tokens[1].substr(7, tokens[1].size() - 8);
                if (bookname == "") {
                    throw invalid{};
                }
            } else if (tokens[1].substr(0, 9) == "-author=\"" && tokens[1][tokens[1].size() - 1] == '\"') {
                author = tokens[1].substr(9, tokens[1].size() - 10);
                if (author == "") {
                    throw invalid{};
                }
            } else if (tokens[1].substr(0, 10) == "-keyword=\"" && tokens[1][tokens[1].size() - 1] == '\"') {
                keyword = tokens[1].substr(10, tokens[1].size() - 11);
                if (keyword == "") {
                    throw invalid{};
                }
            } else {
                throw invalid{};
            }
            if ((isbn != "" && !IsBookInfoValid_1(isbn)) || (bookname != "" && !IsBookInfoValid_2(bookname)) ||
                (author != "" && !IsBookInfoValid_2(author)) || (keyword != "" && !IsBookInfoValid_2(keyword))) {
                throw invalid{};
            }
            if (keyword != "") {
                for (auto x : keyword) {
                    if (x == '|') {
                        throw invalid{};
                    }
                }
            }
            res_book = bookmanager.SearchBook(isbn, bookname, author, keyword);
        }
        if (res_book.size() == 0) {
            return "\n";
        }
        std::vector<Book> now = bookmanager.SortBook(res_book);
        std::string res;
        for (int i = 0; i < res_book.size(); i++) {
            res += now[i].ISBN;
            res.push_back('\t');
            res += now[i].bookname;
            res.push_back('\t');
            res += now[i].author;
            res.push_back('\t');
            res += now[i].keyword;
            res.push_back('\t');
            res += Changetostring(now[i].price);
            res.push_back('\t');
            res += std::to_string(now[i].num);
            res.push_back('\n');
        }
        return res;
    } else if (tokens[0] == "buy") {
        if (tokens.size() != 3) {
            throw invalid{};
        }
        if (accountmanager.getCurrentPrivilege() < 1) {
            throw invalid{};
        }
        if (!IsBookInfoValid_1(tokens[1]) || !IsBookInfoValid_3(tokens[2])) {
            throw invalid{};
        }
        long long quantity = Tolong(tokens[2]);
        double res = bookmanager.BuyBook(tokens[1], quantity);
        if (res < 0) {
            throw invalid{};
        } else {
            logmanager.InsertFinance(res);
            return Changetostring(res) + "\n";
        }
    } else if (tokens[0] == "select") {
        if (accountmanager.getCurrentPrivilege() < 3) {
            throw invalid{};
        }
        if (tokens.size() != 2) {
            throw invalid{};
        }
        if (!IsBookInfoValid_1(tokens[1])) {
            throw invalid{};
        }
        accountmanager.selectBook(bookmanager.SelectBook(tokens[1]));
        return "";
    } else if (tokens[0] == "modify") {
        int pos = accountmanager.getCurrentSelectBook();
        if (pos < 0) {
            throw invalid{};
        }
        if (tokens.size() <= 1) {
            throw invalid{};
        }
        if (accountmanager.getCurrentPrivilege() < 3) {
            throw invalid{};
        }
        std::string isbn = "", bookname = "", author = "", keyword = "", price_str = "";
        double price;
        for (int i = 1; i < tokens.size(); i++) {
            if (tokens[i].substr(0, 6) == "-ISBN=") {
                if (isbn != "") {
                    throw invalid{}; 
                }
                isbn = tokens[i].substr(6, tokens[i].size() - 6);
                if (isbn == "") {
                    throw invalid{};
                }
            } else if (tokens[i].substr(0, 7) == "-name=\"" && tokens[i][tokens[i].size() - 1] == '\"') {
                if (bookname != "") {
                    throw invalid{}; 
                }
                bookname = tokens[i].substr(7, tokens[i].size() - 8);
                if (bookname == "") {
                    throw invalid{};
                }
            } else if (tokens[i].substr(0, 9) == "-author=\"" && tokens[i][tokens[i].size() - 1] == '\"') {
                if (author != "") {
                    throw invalid{}; 
                }
                author = tokens[i].substr(9, tokens[i].size() - 10);
                if (author == "") {
                    throw invalid{};
                }
            } else if (tokens[i].substr(0, 10) == "-keyword=\"" && tokens[i][tokens[i].size() - 1] == '\"') {
                if (keyword != "") {
                    throw invalid{}; 
                }
                keyword = tokens[i].substr(10, tokens[i].size() - 11);
                if (keyword == "") {
                    throw invalid{};
                }
            } else if (tokens[i].substr(0, 7) == "-price=") {
                if (price_str != "") {
                    throw invalid{};
                }
                price_str = tokens[i].substr(7, tokens[i].size() - 7);
                if (price_str == "") {
                    throw invalid{};
                }
            } else {
                throw invalid{};
            }
        }
        // std::cerr << keyword << " " << IsmodifyKeyValid(keyword) << "\n";
        if ((isbn != "" && !IsBookInfoValid_1(isbn)) || (bookname != "" && !IsBookInfoValid_2(bookname)) || (price_str != "" && !IsBookInfoValid_4(price_str)) || 
            (author != "" && !IsBookInfoValid_2(author)) || (keyword != "" && !IsBookInfoValid_2(keyword))) {
            // std::cout << isbn << " " << bookname << " " << price_str << " " << author << " " <<keyword << "\n";
            // std::cout << "hereout\n" << IsBookInfoValid_2(keyword) << "\n" << author << "\n" << IsBookInfoValid_2(author)  << "\n"; 
            throw invalid{};
        }
        if (price_str != "") {
            price = Todouble(price_str);
        } else {
            price = -1;
        }
        
        if (keyword != "" && !IsmodifyKeyValid(keyword)) {
            throw invalid{};
        }
        if (!bookmanager.Modify(pos, isbn, bookname, author, keyword, price)) {
            throw invalid{};
        }
        return "";
    } else if (tokens[0] == "import") {
        if (tokens.size() != 3) {
            throw invalid{};
        }
        if (accountmanager.getCurrentPrivilege() < 3) {
            throw invalid{};
        }
        if (!IsBookInfoValid_3(tokens[1]) || !IsBookInfoValid_4(tokens[2])) {
            throw invalid{};
        }
        long long quantity = Tolong(tokens[1]);
        double totalcost = Todouble(tokens[2]);
        if (!bookmanager.ImportBook(accountmanager.getCurrentSelectBook(), quantity, totalcost)) {
            throw invalid{};
        }
        logmanager.InsertFinance(-totalcost);
        return "";
    } else if (tokens[0] == "log" && tokens.size() == 1) {
        if (accountmanager.getCurrentPrivilege() < 7) {
            throw invalid{};
        }
        return "";
    } else if (tokens.size() == 2 && tokens[0] == "report" && tokens[1] == "finance") {
        if (accountmanager.getCurrentPrivilege() < 7) {
            throw invalid{};
        }
        
        return "";
    } else if (tokens.size() == 2 && tokens[0] == "report" && tokens[1] == "employee") {
        if (accountmanager.getCurrentPrivilege() < 7) {
            throw invalid{};
        }
        return "";
    } else {
        throw invalid{};
    }
}
void Bookstore::run() {
    std::string s;
    while (std::getline(std::cin, s)) {
        try {
            std::string res = runline(s);
            if (res == "") {
                continue;
            }
            std::cout << res;
        } catch (const invalid) {
            std::cout << "Invalid\n";
        } catch(const End) {
            return ;
        }
    }
}