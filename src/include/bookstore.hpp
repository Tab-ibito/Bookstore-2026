#pragma once

#include "account.hpp"
#include "book.hpp"
#include "character.hpp"
#include "db_manager.hpp"
#include "logger.hpp"
#include <fstream>
#include <stack>
#include <string>
#include <vector>

class Bookstore {
  private:
    const char* BOOKS_PATH = "books.dat";
    const char* FINANCE_PATH = "finance.dat";
    const char* LOG_PATH = "log.dat";
    AccountManager accountManager;
    DBManager<Book> bookDatabase{BOOKS_PATH};
    Logger logger{FINANCE_PATH, LOG_PATH};
    long long income = 0;
    long long totalCost = 0;
    std::string showPrice(long long input) const;
    std::string currentActor();

  public:
    Bookstore();
    ~Bookstore() = default;
    // 用户操作
    bool login(std::string& userID, std::string& password);
    bool logout();
    bool signup(std::string& userID, std::string& password, std::string username);
    bool addUser(std::string& userID, std::string& password, int privilege, std::string username);
    bool modifyPassword(std::string& userID, std::string& currentPassword, std::string& newPassword);
    bool deleteUser(std::string& userID);
    void printUsers();

    // 图书系统
    bool buy(std::string& ISBN, int quantity);
    bool select(std::string& ISBN);
    bool import(int quantity, long long totalCost);
    bool modifyBook(std::string& ISBN, std::string& bookname, std::string& author, std::string& keyword, long long price);
    bool show(std::string& ISBN, std::string& bookname, std::string& author, std::string& keyword);

    // 日志及财务
    bool showFinance(int count, bool showAll);
    bool showLog();
    bool showFinereport();
    bool showEmployee();
};