#pragma once

#include <fstream>
#include <iostream>
#include <string>
#include <cstring>
#include <vector>
#include "db_manager.hpp"

class Character {
    private:
    char userID[31];
    char password[31];
    int privilege;
    char username[31];

    public:
    Character() = default;
    explicit Character(std::string& userID, std::string& password, int privilege, std::string& username); 
    ~Character() = default;

    friend std::ostream& operator<< (std::ostream& os, const Character& c) {
        std::cout << c.userID << '\t' << c.password << '\t' << c.privilege << '\t' << c.username;
        return os;
    }

    std::string getPassword();
    void setPassword(std::string& newPassword);
    int getPrivilege();
    const char* key();

    // 业务
    void find(); // 查询图书
    void buy(); // 购买图书
    
    void stock(); // 进货
    void entry(); // 录入图书
    void modify(); // 修改
    void create_user(); // 创建用户
};