#include "BookManager.h"
#include <filesystem>
#include <vector>

int BookManager::Getbook(std::string isbn) {
    std::vector<int> res = isbn_pos.find(isbn);
    if (res.empty()) {
        return -1;
    } else {
        return res[0];
    }
}

BookManager::BookManager() : book_river("book_contents_file"), isbn_pos("isbn_pos"),
                             name_pos("name_pos"), author_pos("author_pos"), keyword_pos("keyword_pos"){
    if (!std::filesystem::exists("book_contents_file")) {
        book_river.initialise();
    }
}
std::vector<Book> BookManager::SearchBook(std::string ISBN, std::string bookname, std::string author, std::string keyword) {
    std::vector<int> pos;
    if (ISBN != "") {
        pos = isbn_pos.find(ISBN);
    }
    if (bookname != "") {
        pos = name_pos.find(bookname);
    }
    if (author != "") {
        pos = author_pos.find(author);
    }
    if (keyword != "") {
        pos = keyword_pos.find(keyword);
    }
    Book now;
    std::vector<Book> res;
    for (auto x : pos) {
        book_river.read(now, x);
        res.push_back(now);
    }
    return res;
}
double BookManager::BuyBook(std::string ISBN, int Quantity) {
    if (Quantity <= 0) {
        return -1;
    }
    int pos = Getbook(ISBN);
    if (pos == -1) {
        return -1;
    }
    Book now;
    book_river.read(now, pos);
    now.num -= Quantity;
    return now.price * Quantity;
}

int BookManager::Addbook(std::string ISBN) {
    Book now;
    std::strcpy(now.ISBN, ISBN.c_str());
    int pos = book_river.write(now);
    isbn_pos.insert(ISBN, pos);
    return pos;
}

int BookManager::SelectBook(std::string ISBN) {
    int pos = Getbook(ISBN);
    if (pos == -1) {
        pos = Addbook(ISBN);
    }
    return pos;
}
void BookManager::Modify(int pos, std::string ISBN, std::string bookname, std::string author, std::string keyword, long long price) {
    Book now;
    book_river.read(now, pos);
    if (ISBN != "") {
        if (ISBN == now.ISBN) {
            return ;
        }
        isbn_pos.erase(now.ISBN, pos);
        std::strcpy(now.ISBN, ISBN.c_str());
        isbn_pos.insert(now.ISBN, pos);
    }
    if (bookname != "") {
        name_pos.erase(now.bookname, pos);
        std::strcpy(now.bookname, bookname.c_str());
        isbn_pos.insert(now.bookname, pos);
    }
    if (author != "") {
        author_pos.erase(now.author, pos);
        std::strcpy(now.author, author.c_str());
        author_pos.insert(now.author, pos);
    }
    if (keyword != "") {
        // std::vector<std::string> keyword;
    }
    if (price != -1) {
        now.price = price;
    }
    book_river.update(now, pos);

}
void BookManager::ImportBook(int bookpos, long long num, double totalcost) {

}