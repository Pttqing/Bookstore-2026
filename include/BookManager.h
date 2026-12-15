#ifndef BOOKSTORE_BOOKMANAGER_HPP
#define BOOKSTORE_BOOKMANAGER_HPP

#include "MemoryRiver.hpp"
#include "database.h"
#include <string>

const int MAXISBN = 20, MAXLEN = 60;

struct Book {
    char ISBN[MAXISBN + 1], bookname[MAXLEN + 1], author[MAXLEN + 1], keyword[MAXLEN + 1];
    long long price, num;
};

class BookManager {
private:
    BookManager();
    MemoryRiver<Book, 1> book_river;
    DataBase isbook_pos;
public:
    Book SearchBook(std::string ISBN, std::string bookname, std::string author, std::string keyword);
    void BuyBook(std::string ISBN, int Quantity);
    int SelectBook(std::string ISBN);
    void Modify(std::string ISBN, std::string bookname, std::string author, std::string keyword, long long price);
    void ImportBook(long long bookpos, long long num, long long totalcost);
};

#endif