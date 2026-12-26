/**
 * Dosya: StudentMenu.cpp
 * Yazar: Ahmet Faruk Tulumen (152120231124)
 * Tarih: 26.12.2026
 * Aciklama: StudentMenu sinifinin method gerceklemesi.
 */

#include "StudentMenu.h"
#include "Assessment.h"
#include "Course.h"
#include "Department.h"
#include "Enrollment.h"
#include "Student.h"
#include "SystemException.h"
#include <cstddef>
#include <iomanip>
#include <iostream>
#include <limits>
#include <vector>

StudentMenu::StudentMenu(Student& student) : student(student) {}

void StudentMenu::display(Department& dept) {
    const int maxID = std::numeric_limits<int>::max();
    while (true) {
        std::cout << "\n--- Ogrenci Menusu (" << student.getName() << ") ---\n"
                  << "1. Dersleri listele\n2. Derse kaydol\n3. Dersi birak\n"
                  << "4. Derslerimi ve notlarimi goster\n5. Oturumu kapat\n";
        const int choice = readInt("Secim: ", 1, 5);
        if (choice == 5) {
            return;
        }
        // Hata olursa program cokmez, mesaj yazilip menuye donulur
        try {
            if (choice == 1) {
                dept.listCourses();
            } else if (choice == 2) {
                const int courseID = readInt("Ders ID: ", 1, maxID);
                dept.enroll(&student, courseID);  // kredi, kontenjan, cift kayit kontrolu
                std::cout << "Derse kayit basarili.\n";
            } else if (choice == 3) {
                const int courseID = readInt("Ders ID: ", 1, maxID);
                dept.findCourse(courseID)->drop(student.getID());
                std::cout << "Ders birakildi.\n";
            } else {
                showMyCourses(dept);
            }
        } catch (const SystemException& e) {
            std::cout << "Hata: " << e.what() << "\n";
        }
    }
}

void StudentMenu::showMyCourses(Department& dept) const {
    const std::vector<Course*> courses = dept.getCoursesOfStudent(student.getID());
    std::cout << "\nToplam kredi: " << dept.totalCredits(student.getID())
              << "/" << student.getMaxCredits() << "\n";
    if (courses.empty()) {
        std::cout << "Kayitli oldugunuz ders yok.\n";
        return;
    }

    const std::ios::fmtflags oldFlags = std::cout.flags();
    const std::streamsize oldPrecision = std::cout.precision();
    std::cout << std::fixed << std::setprecision(2);

    for (std::size_t i = 0; i < courses.size(); ++i) {
        const Course& course = *courses[i];
        std::cout << "\n[" << course.getID() << "] " << course.getName()
                  << " (" << course.getCredits() << " kredi)\n";

        const std::vector<Enrollment>& list = course.getEnrollments();
        for (std::size_t k = 0; k < list.size(); ++k) {
            // Ogrenci yalnizca kendi notlarini gorur
            if (list[k].getStudent()->getID() != student.getID()) {
                continue;
            }
            const std::vector<Assessment*>& items = course.getAssessments();
            for (std::size_t j = 0; j < items.size(); ++j) {
                std::cout << "  " << items[j]->getName() << ": ";
                if (j < list[k].getScores().size()) {
                    std::cout << list[k].getScores()[j] << "\n";
                } else {
                    std::cout << "-\n";  // not girisi henuz baslamadi
                }
            }
            if (course.getStatus() == CourseStatus::Finalized) {
                std::cout << "  Ortalama: " << list[k].getAverage()
                          << " | Harf: " << list[k].getLetterGrade() << "\n";
            } else {
                std::cout << "  Harf notu henuz kesinlesmedi.\n";
            }
        }
    }

    std::cout.flags(oldFlags);
    std::cout.precision(oldPrecision);
}
