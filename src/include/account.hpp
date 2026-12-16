/* Manage Accounts. */
#pragma once

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include "character.hpp"
#include "db_manager.hpp"

class AccountManager {
    private:
    const char* PATH = "users.dat";
    std::vector<Character> loginStack; // 登录栈
    std::vector<std::string> selected; // 选中的图书
    DBManager<Character> database{PATH}; // 离线文件管理

    public:
    // 权限划分常量
    const int OWNER = 7;
    const int SELLER = 3;
    const int GUEST = 1;
    const int VISITOR = 0;

    explicit AccountManager(); // 自动创建 root
    ~AccountManager() = default;

    // 捷径方法
    Character& currentUser(); // 返回现在的 user 外部方法校验栈空
    std::string& currentSelected(); // 记录选中图书
    void flushSelected(std::string& oldKey, std::string& newKey); // 刷新选中图书列表，可能存在键值变化
    bool hasUser(std::string& userID); // 查询有无相应 user

    // 外部方法
    bool isLogged();
    bool login(std::string& userID, std::string& password);
    bool logout();
    bool signup(std::string& userID, std::string& password, std::string& username);
    bool modifyPassword(std::string& userID, std::string& currentPassword, std::string& newPassword);
    bool addUser(std::string& userID, std::string& password, int privilege, std::string& username);
    bool deleteUser(std::string& userID);

    // 调试用
    void printUsers();
};