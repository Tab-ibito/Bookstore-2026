#include "include/logger.hpp"

Logger::Logger(const char* financePath, const char* logPath)
    : financePath(financePath), logPath(logPath) {}

bool Logger::readFinance(int count, bool showAll, long long& income, long long& cost) {
    income = 0;
    cost = 0;
    file.clear();
    file.open(financePath, std::ios::in);
    std::vector<long long> buf;
    if (file.is_open()) {
        std::string line;
        while (std::getline(file, line)) {
            if (!line.empty()) {
                buf.push_back(std::stoll(line));
            }
        }
        file.close();
    }
    file.clear();
    int lineCount = static_cast<int>(buf.size());
    if (showAll) {
        for (int i = 0; i < lineCount; i++) {
            if (buf[i] > 0) income += buf[i];
            else cost -= buf[i];
        }
    } else {
        if (count > lineCount || count < 0) return false;
        for (int i = lineCount - count; i < lineCount; i++) {
            if (buf[i] > 0) income += buf[i];
            else cost -= buf[i];
        }
    }
    return true;
}

void Logger::writeFinance(long long amount) {
    file.clear();
    file.open(financePath, std::ios::out | std::ios::app);
    file << amount << '\n';
    file.close();
}

void Logger::writeLog(const std::string& entry) {
    file.clear();
    file.open(logPath, std::ios::out | std::ios::app);
    file << entry << '\n';
    file.close();
}

void Logger::printLog() {
    printAll(logPath.c_str());
}

void Logger::printFinereport() {
    file.clear();
    file.open(logPath, std::ios::in);
    std::cout << "================ Finance Report ================\n";
    int count = 0;
    if (file.is_open()) {
        std::string line;
        while (std::getline(file, line)) {
            if (line.rfind("[import]", 0) == 0 || line.rfind("[buy]", 0) == 0) {
                std::cout << ++count << ". " << line << '\n';
            }
        }
        file.close();
    }
    file.clear();
    if (count == 0) {
        std::cout << "(No financial records)\n";
    }
    std::cout << "================================================\n";
}

void Logger::printEmployee() {
    file.clear();
    file.open(logPath, std::ios::in);
    std::cout << "============ Employee Work Report ==============\n";
    int count = 0;
    if (file.is_open()) {
        std::string line;
        while (std::getline(file, line)) {
            if (line.rfind("[useradd]", 0) == 0 || line.rfind("[delete]", 0) == 0 ||
                line.rfind("[select]", 0) == 0 || line.rfind("[modify]", 0) == 0 ||
                line.rfind("[import]", 0) == 0) {
                std::cout << ++count << ". " << line << '\n';
            }
        }
        file.close();
    }
    file.clear();
    if (count == 0) {
        std::cout << "(No employee records)\n";
    }
    std::cout << "================================================\n";
}

void Logger::printAll(const char* path) {
    file.clear();
    file.open(path, std::ios::in);
    if (!file.is_open()) {
        file.clear();
        return;
    }
    std::string line;
    while (std::getline(file, line)) {
        std::cout << line << std::endl;
    }
    file.close();
    file.clear();
}
