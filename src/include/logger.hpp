#pragma once
#include <fstream>
#include <iostream>
#include <vector>

class Logger {
    private:
    std::fstream file;
    std::string path;
    public:
    explicit Logger(const char* path);
    ~Logger() = default;
    bool readFinance(int count, bool showAll, long long& income, long long& cost);
    void writeFinance(long long amount);
};