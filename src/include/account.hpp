/* Manage Accounts. */

#include <iostream>
#include <fstream>
#include <string>
#include <stack>
#include "character.hpp"

class AccountManager {
    private:
    std::stack<Character*> loginStack; // 登录栈，记录登录历史（不记录当前）
    Character* currentUser; // 现在登录的 User

    // 权限划分常量
    const size_t OWNER = 7;
    const size_t SELLER = 3;
    const size_t GUEST = 1;
    const size_t VISITOR = 0;

    public:
    explicit AccountManager(); // 自动创建 root
    ~AccountManager();

    bool login(std::string& userID);
    bool logout();
    bool signup(std::string& userID, std::string& password, std::string& username);
    bool modifyPassword(std::string currentPassword, std::string newPassword);
    bool addUser(std::string& userID, std::string& password, size_t privilege; std::string& username);
    bool deleteUser(std::string& userID);
}