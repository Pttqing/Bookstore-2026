#ifndef BOOKSTORE_BOOKMANAGER_HPP
#define BOOKSTORE_BOOkMANAGER_HPP

#include <string>

struct Book {
    std::string ISBN, bookname, author, keyword;
    long long price, num;
};

class BookManager {
private:
    BookManager();
public:
    Book SearchBook(std::string ISBN, std::string bookname, std::string author, std::string keyword);
    void BuyBook(std::string ISBN, int Quantity);
    int SelectBook(std::string ISBN);
    void Modify(std::string ISBN, std::string bookname, std::string author, std::string keyword, long long price);
    void ImportBook(long long bookpos, long long num, long long totalcost);
};

#endif