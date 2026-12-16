#ifndef BOOKSTORE_BOOKMANAGER_HPP
#define BOOKSTORE_BOOKMANAGER_HPP

#include "MemoryRiver.hpp"
#include "database.h"
#include <string>
#include <vector>

const int MAXISBN = 20, MAXLEN = 60;

struct Book {
    char ISBN[MAXISBN + 1] = "", bookname[MAXLEN + 1] = "", author[MAXLEN + 1] = "", keyword[MAXLEN + 1] = "";
    long long num = 0;
    double price = 0;
    bool operator < (const Book &x) const {
        return strcmp(ISBN, x.ISBN) < 0;
    }
};

class BookManager {
private:
    MemoryRiver<Book, 1> book_river;
    DataBase isbn_pos;
    DataBase name_pos;
    DataBase author_pos;
    DataBase keyword_pos;
    int Getbook(std::string isbn);
    int Addbook(std::string isbn);
    std::vector<std::string> GetKeyWord(std::string keyword);
public:
    BookManager();
    std::vector<int> SearchBook(std::string ISBN, std::string bookname, std::string author, std::string keyword);
    double BuyBook(std::string ISBN, int Quantity);
    int SelectBook(std::string ISBN);
    bool Modify(int pos, std::string ISBN, std::string bookname, std::string author, std::string keyword, double price);
    bool ImportBook(int bookpos, long long num, double totalcost);
    Book GetBook(int pos);
    std::vector<Book> SortBook(std::vector<int> pos);
};

#endif