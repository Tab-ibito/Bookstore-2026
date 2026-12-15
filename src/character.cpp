#include "include/character.hpp"

Character::Character(std::string& userID, std::string& password, int privilege, std::string& username) : privilege(privilege) {
    memset(this->userID, 0, sizeof(this->userID));
    memset(this->password, 0, sizeof(this->password));
    memset(this->username, 0, sizeof(this->username));
    memcpy(this->userID, userID.c_str(), 30);
    memcpy(this->password, password.c_str(), 30);
    memcpy(this->username, username.c_str(), 30);
}

std::string Character::getPassword() {
    return password;
}

void Character::setPassword(std::string& newPassword) {
    memset(this->password, 0, sizeof(password));
    memcpy(this->password, newPassword.c_str(), 30);
}

int Character::getPrivilege() {
    return privilege;
}

const char* Character::key() {
    return userID;
}