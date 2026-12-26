/**
 * Dosya: Instructor.cpp
 * Yazar: Ahmet Faruk Tulumen (152120231124)
 * Tarih: 26.12.2026
 * Aciklama: Instructor sinifinin method gerceklemesi.
 */

#include "Instructor.h"
#include "InstructorMenu.h"
#include <iostream>

Instructor::Instructor(int userID, const std::string& name, const std::string& username,
                       const std::string& password, const std::string& title)
    : User(userID, name, username, password), title(title) {}

std::string Instructor::getTitle() const { return title; }

std::string Instructor::getRole() const { return "Instructor"; }

void Instructor::showMenu(Department& dept) {
    InstructorMenu menu(*this);
    menu.display(dept);
}

void Instructor::printProperties() const {
    std::cout << "[" << getID() << "] " << title << " " << getName()
              << " | Kullanici adi: " << getUsername()
              << " | Rol: " << getRole() << "\n";
}
