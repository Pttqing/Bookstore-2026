#include "BookManager.h"
#include <filesystem>
#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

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
std::vector<int> BookManager::SearchBook(std::string ISBN, std::string bookname, std::string author, std::string keyword) {
    std::vector<int> pos;
    if (ISBN != "") {
        pos = isbn_pos.find(ISBN);
    } else if (bookname != "") {
        pos = name_pos.find(bookname);
    } else if (author != "") {
        pos = author_pos.find(author);
    } else if (keyword != "") {
        pos = keyword_pos.find(keyword);
    } else {
        pos = isbn_pos.getall();
    }
    return pos;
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
    if (now.num < Quantity) {
        return -1;
    }
    now.num -= Quantity;
    book_river.update(now, pos);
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
    // std::cerr << ISBN << " " << pos << "\n";
    if (pos == -1) {
        pos = Addbook(ISBN);
    }
    return pos;
}

std::vector<std::string> BookManager::GetKeyWord(std::string keyword) {
    std::string key = "";
    std::vector<std::string> res;
    for (int i = 0; i < keyword.size(); i++) {
        if (keyword[i] == '|') {
            res.push_back(key);
            key = "";
            continue;
        }
        key.push_back(keyword[i]);
    }
    if(key != "") {
        res.push_back(key);
    }
    return res;
}

bool BookManager::Modify(int pos, std::string ISBN, std::string bookname, std::string author, std::string keyword, double price) {
    Book now;
    book_river.read(now, pos);
    if (ISBN != "") {
        if (ISBN == now.ISBN) {
            return false;
        }
        if (Getbook(ISBN) != -1) {
            return false;
        }
        isbn_pos.erase(now.ISBN, pos);
        std::strcpy(now.ISBN, ISBN.c_str());
        isbn_pos.insert(now.ISBN, pos);
    }
    if (bookname != "") {
        name_pos.erase(now.bookname, pos);
        std::strcpy(now.bookname, bookname.c_str());
        name_pos.insert(now.bookname, pos);
    }
    if (author != "") {
        author_pos.erase(now.author, pos);
        std::strcpy(now.author, author.c_str());
        author_pos.insert(now.author, pos);
    }
    if (keyword != "") {
        std::vector<std::string> key = GetKeyWord(now.keyword);
        for (auto x : key) {
            keyword_pos.erase(x, pos);
        }
        std::strcpy(now.keyword, keyword.c_str());
        key = GetKeyWord(keyword);
        for (auto x : key) {
            keyword_pos.insert(x, pos);
        }
    }
    if (price != -1) {
        now.price = price;
    }
    book_river.update(now, pos);
    return true;
}
bool BookManager::ImportBook(int pos, long long num, double totalcost) {
    if (num <= 0 || pos <= 0 || totalcost <= 0) {
        return false;
    }
    Book now;
    book_river.read(now, pos);
    now.num += num;
    book_river.update(now, pos);
    return true;
}

Book BookManager::GetBook(int pos) {
    Book now;
    book_river.read(now, pos);
    return now;
}
std::vector<Book> BookManager::SortBook(std::vector<int> pos) {
    std::vector<Book> book;
    for (int i = 0; i < pos.size(); i++) {
        book.push_back(GetBook(pos[i]));
    }
    std::sort(book.begin(), book.end());
    return book;
}