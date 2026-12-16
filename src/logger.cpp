#include "include/logger.hpp"

Logger::Logger(const char* path) {
    this->path = path;
}

bool Logger::readFinance(int count, bool showAll, long long& income, long long& cost) {
    income = 0;
    cost = 0;
    file.open(path, std::ios::in | std::ios::out);
    std::string line;
    std::vector<long long> buf;
    file.seekg(0, std::ios::beg);
    while (std::getline(file, line)) {
        buf.push_back(std::stoll(line));
    }
    int lineCount = buf.size();
    file.close();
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
    file.open(path, std::ios::app);
    file << amount << '\n';
    file.close();
}