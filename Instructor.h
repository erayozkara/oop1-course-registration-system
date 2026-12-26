/**
 * Dosya: Instructor.h
 * Yazar: Ahmet Faruk Tulumen (152120231124)
 * Tarih: 26.12.2026
 * Aciklama: Ogretim elemani kullanicisi.
 */

#ifndef INSTRUCTOR_H
#define INSTRUCTOR_H

#include "User.h"

class Instructor : public User {
private:
    std::string title;

public:
    Instructor(int userID, const std::string& name, const std::string& username,
               const std::string& password, const std::string& title);

    std::string getTitle() const;
    std::string getRole() const override;
    void showMenu(Department& dept) override;
    void printProperties() const override;
};

#endif
