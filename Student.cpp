/**
 * Dosya: Student.cpp
 * Yazar: Ahmet Faruk Tulumen (152120231124)
 * Tarih: 26.12.2026
 * Aciklama: Student sinifinin method gerceklemesi.
 */

#include "Student.h"
#include "StudentMenu.h"
#include <iostream>

Student::Student(int userID, const std::string& name, const std::string& username,
                 const std::string& password, int maxCredits)
    : User(userID, name, username, password), maxCredits(maxCredits) {}

int Student::getMaxCredits() const { return maxCredits; }

std::string Student::getRole() const { return "Student"; }

void Student::showMenu(Department& dept) {
    // Her rol kendi menusunu acar (polymorphism)
    StudentMenu menu(*this);
    menu.display(dept);
}

void Student::printProperties() const {
    std::cout << "[" << getID() << "] " << getName()
              << " | Kullanici adi: " << getUsername()
              << " | Rol: " << getRole()
              << " | Kredi siniri: " << maxCredits << "\n";
}
