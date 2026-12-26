/**
 * Dosya: StudentMenu.h
 * Yazar: Ahmet Faruk Tulumen (152120231124)
 * Tarih: 26.12.2026
 * Aciklama: Ogrenci islemleri menusu.
 */

#ifndef STUDENTMENU_H
#define STUDENTMENU_H

#include "Menu.h"

class Student;

class StudentMenu : public Menu {
private:
    Student& student;

    void showMyCourses(Department& dept) const;

public:
    explicit StudentMenu(Student& student);
    void display(Department& dept) override;
};

#endif
