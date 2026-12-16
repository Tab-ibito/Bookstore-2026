#include "include/bookstore.hpp"
#include "include/parser.hpp"
#include <iostream>
#include <string>
#include <vector>

int main() {
    std::string line;
    std::vector<std::string> tokens;
    Bookstore bookstore;

    while (std::getline(std::cin, line)) {
        try {
            if (!parser::tokenize(line, tokens)) {
                std::cout << "Invalid\n";
                continue;
            }
            if (tokens.empty())
                continue; // 空格或空行合法且无输出
            // 根据 tokens[0] 分发指令
            if (tokens[0] == "exit" || tokens[0] == "quit") {
                // 退出
                if (tokens.size() == 1)
                    break;
                throw 1;
            }
            if (tokens[0] == "su") {
                // su [UserID] ([Password])?
                if (tokens.size() == 2) {
                    if (!validator::isUserIdOrPassword(tokens[1]))
                        throw 1;
                    std::string password = "";
                    if (!bookstore.login(tokens[1], password))
                        throw 1;
                } else if (tokens.size() == 3) {
                    if (!validator::isUserIdOrPassword(tokens[1]) || !validator::isUserIdOrPassword(tokens[2]))
                        throw 1;
                    if (!bookstore.login(tokens[1], tokens[2]))
                        throw 1;
                } else
                    throw 1;
                continue;
            }
            if (tokens[0] == "logout") {
                if (tokens.size() != 1)
                    throw 1;
                else {
                    if (!bookstore.logout())
                        throw 1;
                }
                continue;
            }
            if (tokens[0] == "register") {
                if (tokens.size() != 4 || !validator::isUserIdOrPassword(tokens[1]) ||
                    !validator::isUserIdOrPassword(tokens[2]) || !validator::isUsername(tokens[3]))
                    throw 1;
                if (!bookstore.signup(tokens[1], tokens[2], tokens[3]))
                    throw 1;
                continue;
            }
            if (tokens[0] == "useradd") {
                int privilege = 0;
                if (tokens.size() != 5 || !validator::isUserIdOrPassword(tokens[1]) ||
                    !validator::isUserIdOrPassword(tokens[2]) || !validator::isPrivilege(tokens[3], privilege) ||
                    !validator::isUsername(tokens[4]))
                    throw 1;
                if (!bookstore.addUser(tokens[1], tokens[2], privilege, tokens[4]))
                    throw 1;
                continue;
            }
            if (tokens[0] == "passwd") {
                if (tokens.size() == 3) {
                    if (!validator::isUserIdOrPassword(tokens[1]) || !validator::isUserIdOrPassword(tokens[2]))
                        throw 1;
                    std::string currentPassword = "";
                    if (!bookstore.modifyPassword(tokens[1], currentPassword, tokens[2]))
                        throw 1;
                } else if (tokens.size() == 4) {
                    if (!validator::isUserIdOrPassword(tokens[1]) || !validator::isUserIdOrPassword(tokens[2]) ||
                        !validator::isUserIdOrPassword(tokens[3]))
                        throw 1;
                    if (!bookstore.modifyPassword(tokens[1], tokens[2], tokens[3]))
                        throw 1;
                } else
                    throw 1;
                continue;
            }
            if (tokens[0] == "delete") {
                if (tokens.size() != 2 || !validator::isUserIdOrPassword(tokens[1])) 
                    throw 1;
                if (!bookstore.deleteUser(tokens[1]))
                    throw 1;
                continue;
            }
            if (tokens[0] == "printusers") {
                // 调试用，直接输出所有 users 信息
                bookstore.printUsers();
                continue;
            }
            if (tokens[0] == "show") {
                if (tokens.size() >= 2 && tokens[1] == "finance") {
                    // show finance ([Count])?
                    if (tokens.size() == 2) {
                        if (!bookstore.showFinance(0, true))
                            throw 1;
                    } else if (tokens.size() == 3) {
                        int count = 0;
                        if (!validator::parseIntField(tokens[2], count))
                            throw 1;
                        if (!bookstore.showFinance(count, false))
                            throw 1;
                    } else {
                        throw 1;
                    }
                    continue;
                }
                // show (-ISBN=[ISBN] | -name="[BookName]" | -author="[Author]" | -keyword="[Keyword]")?
                std::string ISBN, bookname, author, keyword;
                if (tokens.size() == 1) {
                    if (!bookstore.show(ISBN, bookname, author, keyword))
                        throw 1;
                } else if (tokens.size() == 2) {
                    std::vector<std::string> segments;
                    if (parser::extractOption(tokens[1], "-ISBN=", false, ISBN)) {
                        if (!validator::isISBN(ISBN))
                            throw 1;
                    } else if (parser::extractOption(tokens[1], "-name=", true, bookname)) {
                        if (!validator::isBookText(bookname))
                            throw 1;
                    } else if (parser::extractOption(tokens[1], "-author=", true, author)) {
                        if (!validator::isBookText(author))
                            throw 1;
                    } else if (parser::extractOption(tokens[1], "-keyword=", true, keyword)) {
                        if (!validator::parseKeywords(keyword, segments, false))
                            throw 1;
                    } else {
                        throw 1;
                    }
                    if (!bookstore.show(ISBN, bookname, author, keyword))
                        throw 1;
                } else {
                    throw 1;
                }
                continue;
            }
            if (tokens[0] == "buy") {
                // buy [ISBN] [Quantity]
                int quantity = 0;
                if (tokens.size() != 3 || !validator::isISBN(tokens[1]) ||
                    !validator::parseIntField(tokens[2], quantity))
                    throw 1;
                if (!bookstore.buy(tokens[1], quantity))
                    throw 1;
                continue;
            }
            if (tokens[0] == "select") {
                // select [ISBN]
                if (tokens.size() != 2 || !validator::isISBN(tokens[1]))
                    throw 1;
                if (!bookstore.select(tokens[1]))
                    throw 1;
                continue;
            }
            if (tokens[0] == "modify") {
                // modify (-ISBN=[ISBN] | -name="[BookName]" | -author="[Author]" | -keyword="[Keyword]" | -price=[Price])+
                if (tokens.size() < 2)
                    throw 1;
                std::string ISBN = "" , bookname = "", author = "", keyword = "";
                long long price = -1;
                bool hasISBN = false, hasName = false, hasAuthor = false, hasKeyword = false, hasPrice = false;
                for (size_t i = 1; i < tokens.size(); ++i) {
                    std::string val;
                    std::vector<std::string> segments;
                    if (parser::extractOption(tokens[i], "-ISBN=", false, val)) {
                        if (hasISBN || !validator::isISBN(val))
                            throw 1;
                        hasISBN = true;
                        ISBN = val;
                    } else if (parser::extractOption(tokens[i], "-name=", true, val)) {
                        if (hasName || !validator::isBookText(val))
                            throw 1;
                        hasName = true;
                        bookname = val;
                    } else if (parser::extractOption(tokens[i], "-author=", true, val)) {
                        if (hasAuthor || !validator::isBookText(val))
                            throw 1;
                        hasAuthor = true;
                        author = val;
                    } else if (parser::extractOption(tokens[i], "-keyword=", true, val)) {
                        if (hasKeyword || !validator::parseKeywords(val, segments, true))
                            throw 1;
                        hasKeyword = true;
                        keyword = val;
                    } else if (parser::extractOption(tokens[i], "-price=", false, val)) {
                        if (hasPrice || !validator::parsePriceField(val, price))
                            throw 1;
                        hasPrice = true;
                    } else {
                        throw 1;
                    }
                }
                if (!bookstore.modifyBook(ISBN, bookname, author, keyword, price))
                    throw 1;
                continue;
            }
            if (tokens[0] == "import") {
                // import [Quantity] [TotalCost]
                int quantity = 0;
                long long totalCost = 0;
                if (tokens.size() != 3 || !validator::parseIntField(tokens[1], quantity) ||
                    !validator::parsePriceField(tokens[2], totalCost))
                    throw 1;
                if (!bookstore.import(quantity, totalCost))
                    throw 1;
                continue;
            }
            if (tokens[0] == "log") {
                if (tokens.size() != 1)
                    throw 1;
                if (!bookstore.showLog())
                    throw 1;
                continue;
            }
            if (tokens[0] == "report") {
                if (tokens.size() != 2)
                    throw 1;
                if (tokens[1] == "finance") {
                    if (!bookstore.showFinereport())
                        throw 1;
                } else if (tokens[1] == "employee") {
                    if (!bookstore.showEmployee())
                        throw 1;
                } else {
                    throw 1;
                }
                continue;
            }
            throw 1;
        } catch (...) {
            std::cout << "Invalid\n";
        }
    }
    return 0;
}