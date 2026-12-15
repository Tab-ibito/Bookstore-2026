#include "include/book.hpp"

Book::Book() {
    memset(this->ISBN, 0, sizeof(this->ISBN));
    memset(this->bookname, 0, sizeof(this->bookname));
    memset(this->author, 0, sizeof(this->author));
    memset(this->keyword, 0, sizeof(this->keyword));
}

Book::Book(std::string& ISBN) {
    memset(this->ISBN, 0, sizeof(this->ISBN));
    memset(this->bookname, 0, sizeof(this->bookname));
    memset(this->author, 0, sizeof(this->author));
    memset(this->keyword, 0, sizeof(this->keyword));
    memcpy(this->ISBN, ISBN.c_str(), 20);
}

Book::Book(std::string& ISBN, int quantity) : quantity(quantity) {
    memset(this->ISBN, 0, sizeof(this->ISBN));
    memset(this->bookname, 0, sizeof(this->bookname));
    memset(this->author, 0, sizeof(this->author));
    memset(this->keyword, 0, sizeof(this->keyword));
    memcpy(this->ISBN, ISBN.c_str(), 20);
}

Book::Book(std::string& ISBN, std::string& bookname, std::string& author, std::string& keyword) : quantity(0) {
    memset(this->ISBN, 0, sizeof(this->ISBN));
    memset(this->bookname, 0, sizeof(this->bookname));
    memset(this->author, 0, sizeof(this->author));
    memset(this->keyword, 0, sizeof(this->keyword));
    memcpy(this->ISBN, ISBN.c_str(), 20);
    memcpy(this->bookname, bookname.c_str(), 60);
    memcpy(this->author, author.c_str(), 60);
    memcpy(this->keyword, keyword.c_str(), 60);
}

void Book::splitKeyword(std::vector<std::string>& result) {
    // 分隔关键词
    std::string line = keyword;
    int start = 0;
    for (int i=0; i < line.size(); i++) {
        if (line[i] == '|') {
            result.push_back(line.substr(start, i - start));
            start = i + 1;
        }
    }
    result.push_back(line.substr(start, line.size() - start));
}

std::string Book::showPrice(long long input) const {
    long long _int = input / 100;
    long long _frac = input % 100;
    std::string result = std::to_string(_int);
    result += '.';
    if (_frac == 0) {
        result += "00";
    }else if (_frac < 10) {
        result += '0';
        result += std::to_string(_frac);
    } else {
        result += std::to_string(_frac);
    }
    return result;
}

bool Book::buy(int quantity) {
    if (this->quantity < quantity) return false;
    this->quantity -= quantity;
    return true;
}

void Book::import(int quantity) {
    this->quantity += quantity;
}

long long Book::getPrice() {
    return price;
}

bool Book::meet(Book& filter) {
    if (strlen(filter.ISBN) != 0 && strcmp(ISBN, filter.ISBN) != 0)
        return false;
    if (strlen(filter.bookname) != 0 && strcmp(bookname, filter.bookname) != 0)
        return false;
    if (strlen(filter.author) != 0 && strcmp(author, filter.author) != 0)
        return false;
    if (strlen(filter.keyword) != 0 && strcmp(keyword, filter.keyword) != 0) {
        std::vector<std::string> split;
        splitKeyword(split);
        for (auto& item : split) {
            if (strcmp(item.c_str(), filter.keyword) == 0)
                return true;
        }
        return false;
    }
    return true;
}

const char* Book::key() {
    return ISBN;
}

void Book::modify(std::string& ISBN, std::string& bookname, std::string& author, std::string& keyword, long long price = 0) {
    if (!ISBN.empty()) {
        memset(this->ISBN, 0, sizeof(this->ISBN));
        memcpy(this->ISBN, ISBN.c_str(), 20);
    }
    if (!author.empty()) {
        memset(this->author, 0, sizeof(this->author));
        memcpy(this->author, author.c_str(), 60);
    }
    if (!bookname.empty()) {
        memset(this->bookname, 0, sizeof(this->bookname));
        memcpy(this->bookname, bookname.c_str(), 60);
    }
    if (!keyword.empty()) {
        memset(this->keyword, 0, sizeof(this->keyword));
        memcpy(this->keyword, keyword.c_str(), 60);
    }
    if (price >= 0) {
        this->price = price;
    }
}