#pragma once
#include <fstream>
#include <iostream>
#include <string>

class Character {
    private:
    std::string userID;
    size_t privilege;
    std::string selected; // 选择的书本

    public:
    explicit Character() = default; 
    ~Character();

    bool load(std::string& userId); // 从本地文件加载
    void save(); // 保存到本地文件

    // 业务
    void find(); // 查询图书
    void buy(); // 购买图书
    
    void stock(); // 进货
    void entry(); // 录入图书
    void modify(); // 修改
    void create_user(); // 创建用户
};