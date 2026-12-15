#pragma once

#include <cstring>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

class Book {
  private:
    char ISBN[21];
    char bookname[61];
    char author[61];
    char keyword[61];
    int quantity = 0;

    void splitKeyword(std::vector<std::string>& result);
    // 浮点数精度误差
    long long price = 0; // 初始化 0
  public:
    Book();
    Book(std::string& ISBN);
    Book(std::string& ISBN, int quantity);
    Book(std::string& ISBN, std::string& bookname, std::string& author, std::string& keyword);
    ~Book() = default;
    std::string showPrice(long long input) const;

    // 重载输出
    friend std::ostream& operator<<(std::ostream& os, const Book& book) {
        std::string pricePrint = book.showPrice(book.price);
        os << book.ISBN << '\t' << book.bookname << '\t' << book.author << '\t' << book.keyword << '\t'
           << pricePrint << '\t' << book.quantity;
        return os;
    }

    void import(int quantity);
    bool buy(int quantity);
    long long getPrice();
    const char* key();
    bool meet(Book& filter);
    void modify(std::string& ISBN, std::string& bookname, std::string& author, std::string& keyword, long long price);
};