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

bool Bookstore::login(std::string& userID, std::string& password) {
    return accountManager.login(userID, password);
}

bool Bookstore::logout() {
    return accountManager.logout();
}

bool Bookstore::signup(std::string& userID, std::string& password, std::string username) {
    return accountManager.signup(userID, password, username);
}

bool Bookstore::addUser(std::string& userID, std::string& password, int privilege, std::string username) {
    return accountManager.addUser(userID, password, privilege, username);
}

bool Bookstore::modifyPassword(std::string& userID, std::string& currentPassword, std::string& newPassword) {
    return accountManager.modifyPassword(userID, currentPassword, newPassword);
}

bool Bookstore::deleteUser(std::string& userID) {
    return accountManager.deleteUser(userID);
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
    std::cout << showPrice(quantity * target.getPrice()) << std::endl;
    this->income += quantity * target.getPrice();
    bookDatabase.modify(ISBN, target);
    logger.writeFinance(quantity * target.getPrice());
    return true;
}

bool Bookstore::select(std::string& ISBN) {
    if (!accountManager.isLogged() || accountManager.currentUser().getPrivilege() < accountManager.SELLER)
        return false; // 权限不足
    if (!bookDatabase.hasKey(ISBN))
        bookDatabase.insert(ISBN, Book{ISBN});
    accountManager.currentSelected() = ISBN;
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