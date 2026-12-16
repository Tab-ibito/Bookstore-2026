#pragma once
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

class Logger {
    private:
    std::fstream file;
    std::string financePath;
    std::string logPath;

    public:
    explicit Logger(const char* financePath, const char* logPath);
    ~Logger() = default;
    bool readFinance(int count, bool showAll, long long& income, long long& cost);
    void writeFinance(long long amount);
    void writeLog(const std::string& entry);

    void printLog();
    void printFinereport();
    void printEmployee();
    void printAll(const char* path);
};
