#include "include/bookstore.hpp"

std::string Bookstore::showPrice(long long input) const {
    long long _int = input / 100;
    long long _frac = input % 100;
    std::string result = std::to_string(_int);
    result += '.';
    if (_frac == 0) {
        result += "00";
    }else if (_frac < 10) {
        result += '0';
        result += std::to_string(_frac);
    } else {
        result += std::to_string(_frac);
    }
    return result;
}

std::string Bookstore::currentActor() {
    if (!accountManager.isLogged())
        return "visitor";
    return accountManager.currentUser().key();
}

Bookstore::Bookstore() {
    std::string entry = "[start]";
    logger.writeLog(entry);
}

bool Bookstore::login(std::string& userID, std::string& password) {
    std::string actor = currentActor();
    if (!accountManager.login(userID, password))
        return false;
    std::string entry = "[login] " + actor + " -> " + userID;
    logger.writeLog(entry);
    return true;
}

bool Bookstore::logout() {
    std::string actor = currentActor();
    if (!accountManager.logout())
        return false;
    std::string entry = "[logout] " + actor;
    logger.writeLog(entry);
    return true;
}

bool Bookstore::signup(std::string& userID, std::string& password, std::string username) {
    std::string actor = currentActor();
    if (!accountManager.signup(userID, password, username))
        return false;
    std::string entry = "[register] " + actor + " registered " + userID + " (privilege 1, username " + username + ")";
    logger.writeLog(entry);
    return true;
}

bool Bookstore::addUser(std::string& userID, std::string& password, int privilege, std::string username) {
    std::string actor = currentActor();
    if (!accountManager.addUser(userID, password, privilege, username))
        return false;
    std::string entry = "[useradd] " + actor + " added " + userID + " (privilege " + std::to_string(privilege) +
                        ", username " + username + ")";
    logger.writeLog(entry);
    return true;
}

bool Bookstore::modifyPassword(std::string& userID, std::string& currentPassword, std::string& newPassword) {
    std::string actor = currentActor();
    if (!accountManager.modifyPassword(userID, currentPassword, newPassword))
        return false;
    std::string entry = "[passwd] " + actor + " modified password of " + userID;
    logger.writeLog(entry);
    return true;
}

bool Bookstore::deleteUser(std::string& userID) {
    std::string actor = currentActor();
    if (!accountManager.deleteUser(userID))
        return false;
    std::string entry = "[delete] " + actor + " deleted " + userID;
    logger.writeLog(entry);
    return true;
}

void Bookstore::printUsers() {
    accountManager.printUsers();
}

bool Bookstore::buy(std::string& ISBN, int quantity) {
    Book target;
    if (!accountManager.isLogged() || accountManager.currentUser().getPrivilege() < accountManager.GUEST)
        return false; // 权限不足
    if (!bookDatabase.load(ISBN, target)) 
        return false; // 书本不存在
    if (quantity <= 0)
        return false; // 非正数   
    if (!target.buy(quantity))
        return false; // 库存不足
    long long deal = quantity * target.getPrice();
    std::cout << showPrice(deal) << std::endl;
    this->income += deal;
    bookDatabase.modify(ISBN, target);
    logger.writeFinance(deal);
    std::string entry = "[buy] " + currentActor() + " bought " + std::to_string(quantity) + " of " + ISBN +
                        " (+ " + showPrice(deal) + ")";
    logger.writeLog(entry);
    return true;
}

bool Bookstore::select(std::string& ISBN) {
    if (!accountManager.isLogged() || accountManager.currentUser().getPrivilege() < accountManager.SELLER)
        return false; // 权限不足
    if (!bookDatabase.hasKey(ISBN))
        bookDatabase.insert(ISBN, Book{ISBN});
    accountManager.currentSelected() = ISBN;
    std::string entry = "[select] " + currentActor() + " selected " + ISBN;
    logger.writeLog(entry);
    return true;
}

bool Bookstore::import(int quantity, long long totalCost) {
    if (!accountManager.isLogged() || accountManager.currentUser().getPrivilege() < accountManager.SELLER)
        return false; // 权限不足
    if (accountManager.currentSelected().empty())
        return false; // 未选中图书
    if (quantity <= 0 || totalCost <= 0)
        return false; // 非正数
    std::string& ISBN = accountManager.currentSelected();
    this->totalCost += totalCost;
    Book target;
    bookDatabase.load(ISBN, target);
    target.import(quantity);
    bookDatabase.modify(ISBN, target);
    logger.writeFinance(-totalCost);
    std::string entry = "[import] " + currentActor() + " imported " + std::to_string(quantity) + " of " + ISBN +
                        " (- " + showPrice(totalCost) + ")";
    logger.writeLog(entry);
    return true;
}

bool Bookstore::modifyBook(std::string& ISBN, std::string& bookname, std::string& author, std::string& keyword, long long price) {
    // 参数输入问题在 main 函数以及 parser 中校验
    if (!accountManager.isLogged() || accountManager.currentUser().getPrivilege() < accountManager.SELLER)
        return false; // 权限不足
    if (accountManager.currentSelected().empty())
        return false; // 未选中图书
    Book target;
    bookDatabase.load(accountManager.currentSelected(), target);
    std::string oldISBN = accountManager.currentSelected();
    if (oldISBN == ISBN)
        return false; // 相同的 ISBN
    target.modify(ISBN, bookname, author, keyword, price);
    if (!ISBN.empty()) {
        if (bookDatabase.hasKey(ISBN))
            return false; // 新的键值已经存在
        bookDatabase.remove(oldISBN);
        bookDatabase.insert(ISBN, target);
        accountManager.flushSelected(oldISBN, ISBN);
    } else {
        bookDatabase.modify(oldISBN, target);
    }
    std::string entry = "[modify] " + currentActor() + " modified " + oldISBN;
    if (!ISBN.empty()) entry += " -ISBN=" + ISBN;
    if (!bookname.empty()) entry += " -name=\"" + bookname + "\"";
    if (!author.empty()) entry += " -author=\"" + author + "\"";
    if (!keyword.empty()) entry += " -keyword=\"" + keyword + "\"";
    if (price >= 0) entry += " -price=" + showPrice(price);
    logger.writeLog(entry);
    return true;
}

bool Bookstore::show(std::string& ISBN, std::string& bookname, std::string& author, std::string& keyword) {
    if (!accountManager.isLogged() || accountManager.currentUser().getPrivilege() < accountManager.GUEST)
        return false; // 权限不足
    Book filter{ISBN, bookname, author, keyword};
    bookDatabase.show(filter);
    return true;
}

bool Bookstore::showFinance(int count, bool showAll) {
    if (!accountManager.isLogged() || accountManager.currentUser().getPrivilege() < accountManager.OWNER)
        return false; // 权限不足
    long long income, cost;
    if (count == 0 && !showAll) {
        std::cout << std::endl;
        return false;
    }
    if (!logger.readFinance(count, showAll, income, cost))
        return false;
    std::cout << "+ " << showPrice(income) << " - " << showPrice(cost) << std::endl;
    return true;
}

bool Bookstore::showLog() {
    if (!accountManager.isLogged() || accountManager.currentUser().getPrivilege() < accountManager.OWNER)
        return false; // 权限不足
    logger.printLog();
    return true;
}

bool Bookstore::showFinereport() {
    if (!accountManager.isLogged() || accountManager.currentUser().getPrivilege() < accountManager.OWNER)
        return false; // 权限不足
    logger.printFinereport();
    return true;
}

bool Bookstore::showEmployee() {
    if (!accountManager.isLogged() || accountManager.currentUser().getPrivilege() < accountManager.OWNER)
        return false; // 权限不足
    logger.printEmployee();
    return true;
}