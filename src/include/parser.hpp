/* 校验字段合法性 */

#pragma once
#include <cmath>
#include <string>
#include <unordered_set>
#include <vector>

namespace parser {

// 按空格切分一整行指令，并校验整行字符合法性：
// - 仅允许空格 (0x20) 作为空白分隔符，连续空格与首尾空格会被忽略；
// - 其余字符必须为可见 ASCII (0x21 ~ 0x7E)，若出现 \t、控制字符或非 ASCII 则返回 false；
// - 兼容行尾 \r (CRLF)；
// - 空行或全空格行返回 true，且 tokens 为空（合法且无输出）。
inline bool tokenize(const std::string& line, std::vector<std::string>& tokens) {
    tokens.clear();
    size_t len = line.size();
    if (len > 0 && line[len - 1] == '\r') {
        --len;
    }
    size_t i = 0;
    while (i < len) {
        while (i < len && line[i] == ' ') {
            ++i;
        }
        if (i >= len) {
            break;
        }
        size_t start = i;
        while (i < len && line[i] != ' ') {
            auto c = static_cast<unsigned char>(line[i]);
            if (c < 0x21 || c > 0x7E) {
                tokens.clear();
                return false;
            }
            ++i;
        }
        tokens.emplace_back(line, start, i - start);
    }
    return true;
}

// 拆分形如 -ISBN=xxx 或 -name="xxx" 的附加参数字段：
// - 校验前缀完全匹配；
// - 若 quoted 为 true，要求值被一对英文双引号完整包裹；
// - 提取出的内容不能为空（空值返回 false）。
inline bool extractOption(const std::string& token, const std::string& prefix, bool quoted, std::string& out) {
    if (token.size() <= prefix.size() || token.compare(0, prefix.size(), prefix) != 0) {
        return false;
    }
    size_t pos = prefix.size();
    if (quoted) {
        if (token.size() - pos < 3 || token[pos] != '"' || token.back() != '"') {
            return false;
        }
        out.assign(token, pos + 1, token.size() - pos - 2);
    } else {
        out.assign(token, pos, token.size() - pos);
    }
    return !out.empty();
}

} // namespace parser

namespace validator {

inline bool isVisibleAscii(char ch) {
    // 可见 Ascii
    auto c = static_cast<unsigned char>(ch);
    return c >= 0x21 && c <= 0x7E;
}

inline bool isUserIdOrPassword(const std::string& s) {
    // UserID 与 Password 字段
    if (s.empty() || s.size() > 30)
        return false;
    for (unsigned char c : s) {
        bool ok = (c >= '0' && c <= '9') || (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c == '_');
        if (!ok)
            return false;
    }
    return true;
}

inline bool isUsername(const std::string& s) {
    // Username 字段
    if (s.empty() || s.size() > 30)
        return false;
    for (char c : s)
        if (!isVisibleAscii(c))
            return false;
    return true;
}

inline bool isPrivilege(const std::string& s, int& out) {
    // Privilege 字段
    if (s.size() != 1)
        return false;
    if (s[0] != '1' && s[0] != '3' && s[0] != '7')
        return false;
    out = s[0] - '0';
    return true;
}

inline bool isISBN(const std::string& s) {
    // ISBN 字段
    if (s.empty() || s.size() > 20)
        return false;
    for (char c : s)
        if (!isVisibleAscii(c))
            return false;
    return true;
}

inline bool isBookText(const std::string& s) {
    // BookName 与 Author 字段
    if (s.empty() || s.size() > 60)
        return false;
    for (char c : s)
        if (!isVisibleAscii(c) || c == '"')
            return false;
    return true;
}

inline bool parseKeywords(const std::string& s, std::vector<std::string>& segments, bool allowMulti) {
    // Keywords 字项
    if (!isBookText(s))
        return false;
    segments.clear();
    std::unordered_set<std::string> seen;
    size_t start = 0;
    while (true) {
        size_t pos = s.find('|', start);
        std::string seg = (pos == std::string::npos) ? s.substr(start) : s.substr(start, pos - start);
        if (seg.empty())
            return false; // 禁止空段（开头/结尾/连续 ||）
        if (!seen.insert(seg).second)
            return false; // 禁止重复段
        segments.push_back(seg);
        if (pos == std::string::npos)
            break;
        start = pos + 1;
    }
    if (!allowMulti && segments.size() > 1)
        return false;
    return true;
}

inline bool parseIntField(const std::string& s, int& out) { // Quantity / Count
    // 检查 int 输入
    if (s.empty() || s.size() > 10)
        return false;
    long long val = 0;
    for (unsigned char c : s) {
        if (c < '0' || c > '9')
            return false;
        val = val * 10 + (c - '0');
        if (val > 2147483647LL)
            return false;
    }
    out = static_cast<int>(val);
    return true;
}

inline bool parseDoubleField(const std::string& s, double& out) { // Price / TotalCost
    // 检查 double 输入
    if (s.empty() || s.size() > 13)
        return false;
    int dotCount = 0;
    for (size_t i = 0; i < s.size(); ++i) {
        unsigned char c = s[i];
        if (c == '.') {
            if (++dotCount > 1 || i == 0 || i + 1 == s.size())
                return false;
        } else if (c < '0' || c > '9') {
            return false;
        }
    }
    out = std::stod(s);
    return true;
}

inline bool parsePriceField(const std::string& s, long long& out) { // Price / TotalCost（单位：分，即放大 100 倍）
    if (s.empty() || s.size() > 13)
        return false;
    size_t dotPos = std::string::npos;
    for (size_t i = 0; i < s.size(); ++i) {
        unsigned char c = s[i];
        if (c == '.') {
            if (dotPos != std::string::npos || i == 0 || i + 1 == s.size())
                return false;
            dotPos = i;
        } else if (c < '0' || c > '9') {
            return false;
        }
    }
    if (dotPos == std::string::npos) {
        out = std::stoll(s) * 100LL;
        return true;
    }
    size_t fracLen = s.size() - dotPos - 1;
    if (fracLen <= 2) {
        long long intPart = std::stoll(s.substr(0, dotPos));
        long long fracPart = std::stoll(s.substr(dotPos + 1));
        if (fracLen == 1)
            fracPart *= 10;
        out = intPart * 100LL + fracPart;
        return true;
    }
    out = std::llround(std::stod(s) * 100.0);
    return true;
}

} // namespace validator