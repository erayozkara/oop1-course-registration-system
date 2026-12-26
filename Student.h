/**
 * Dosya: Student.h
 * Yazar: Ahmet Faruk Tulumen (152120231124)
 * Tarih: 26.12.2026
 * Aciklama: Ogrenci kullanicisi; kredi siniri tutar.
 */

#ifndef STUDENT_H
#define STUDENT_H

#include "User.h"

class Student : public User {
private:
    int maxCredits;

public:
    Student(int userID, const std::string& name, const std::string& username,
            const std::string& password, int maxCredits = 30);

    int getMaxCredits() const;
    std::string getRole() const override;
    void showMenu(Department& dept) override;
    void printProperties() const override;
};

#endif
