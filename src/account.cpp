#include "include/account.hpp"

explicit AccountManager::AccountManager() {
    std::string userID = "root";
    std::string content = "root,sjtu,root,7\n";
    std::ofstream out("../data/users.txt", std::ios::app);
    out << content;
    out.close();
    currentUser = new Character();
    currentUser.load(userID);
}