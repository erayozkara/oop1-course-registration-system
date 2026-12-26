/**
 * Dosya: User.cpp
 * Yazar: Ahmet Faruk Tulumen (152120231124)
 * Tarih: 26.12.2026
 * Aciklama: User sinifinin method gerceklemesi.
 */

#include "User.h"

User::User(int userID, const std::string& name, const std::string& username,
           const std::string& password)
    : userID(userID), name(name), username(username), password(password) {}

User::~User() {}

int User::getID() const { return userID; }
std::string User::getName() const { return name; }
std::string User::getUsername() const { return username; }

bool User::checkAccount(const std::string& user, const std::string& pass) const {
    return username == user && password == pass;
}
