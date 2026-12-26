/**
 * Dosya: User.h
 * Yazar: Ahmet Faruk Tulumen (152120231124)
 * Tarih: 26.12.2026
 * Aciklama: Sistemdeki tum kullanicilarin soyut temel sinifi.
 */

#ifndef USER_H
#define USER_H

#include <string>

class Department;

class User {
private:
    int userID;
    std::string name;
    std::string username;
    std::string password;

public:
    User(int userID, const std::string& name, const std::string& username,
         const std::string& password);
    // Nesneler User* uzerinden silindigi icin virtual olmak zorunda
    virtual ~User();

    int getID() const;
    std::string getName() const;
    std::string getUsername() const;

    // Sifre disariya verilmez, yalnizca karsilastirilir
    bool checkAccount(const std::string& user, const std::string& pass) const;

    // Alt siniflarin doldurmak zorunda oldugu methodlar
    virtual std::string getRole() const = 0;
    virtual void showMenu(Department& dept) = 0;
    virtual void printProperties() const = 0;
};

#endif
