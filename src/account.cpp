#include "include/account.hpp"

AccountManager::AccountManager() {
    Character root;
    std::string userID = "root";
    std::string password = "sjtu";
    int privilege = OWNER;
    std::string username = "root";
    if (!database.load(userID, root)) {
        root = Character{userID, password, privilege, username};
        database.insert(userID, root);
    }
}

Character& AccountManager::currentUser() {
    return loginStack.back();
}

std::string& AccountManager::currentSelected() {
    return selected.back();
}

void AccountManager::flushSelected(std::string& oldKey, std::string& newKey) {
    for (int i=0 ;i < selected.size(); i++) {
        if (selected[i] == oldKey) selected[i] = newKey;
    }
}

bool AccountManager::hasUser(std::string& userID) {
    return database.hasKey(userID);
}

bool AccountManager::login(std::string& userID, std::string& password) {
    // 登录处理
    Character newUser;
    if (!database.load(userID, newUser)){
        return false; // userID 不存在
    }
    if (password.empty() && (!isLogged() || currentUser().getPrivilege() <= newUser.getPrivilege())){
        return false; // 不允许不输密码
    }
    if (!password.empty() && password != newUser.getPassword()) {
        return false; // 密码错误
    }
    loginStack.push_back(newUser);
    selected.push_back("");
    return true;
}

bool AccountManager::logout() {
    // 登出账户
    if (!isLogged()) return false; // 没有登录态
    if (currentUser().getPrivilege() < GUEST) return false; // 权限不够
    loginStack.pop_back();
    selected.pop_back();
    
    if (isLogged()) {
        std::string userID = currentUser().key();
        database.load(userID, currentUser());
    }
    
    return true;
}

bool AccountManager::isLogged() {
    return !loginStack.empty();
}


bool AccountManager::signup(std::string& userID, std::string& password, std::string& username) {
    // 注册权限为1的用户
    return database.insert(userID, Character{userID, password, GUEST, username});
}

bool AccountManager::modifyPassword(std::string& userID, std::string& currentPassword, std::string& newPassword) {
    // 修改用户密码
    Character target;
    if (!isLogged()) 
        return false; // 登陆栈空
    if (currentUser().getPrivilege() < GUEST) 
        return false; // 权限不够
    if (!database.load(userID, target))
        return false; // 用户不存在
    if (currentPassword.empty() && currentUser().getPrivilege() != OWNER)
        return false; // 不是店主身份不输密码
    if (!isLogged() || (!currentPassword.empty() && currentPassword != target.getPassword()))
        return false; // 密码错误或未登录
    target.setPassword(newPassword);
    return database.modify(userID, target);
}

bool AccountManager::addUser(std::string& userID, std::string& password, int privilege, std::string& username) {
    // 追加用户，只校验权限，键值重复由后台检验
    if (!isLogged() || currentUser().getPrivilege() < SELLER || currentUser().getPrivilege() <= privilege) 
        return false; // 无权限
    return database.insert(userID, Character{userID, password, privilege, username});
}

bool AccountManager::deleteUser(std::string& userID) {
    if (!isLogged() || currentUser().getPrivilege() < OWNER) 
        return false; // 没有权限
    for (auto& c : loginStack) {
        // 已经登录
        if (strcmp(c.key(), userID.c_str()) == 0)
            return false;
    }
    return database.remove(userID);
}

void AccountManager::printUsers() {
    database.print();
}