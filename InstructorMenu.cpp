/**
 * Dosya: InstructorMenu.cpp
 * Yazar: Ahmet Faruk Tulumen (152120231124)
 * Tarih: 26.12.2026
 * Aciklama: InstructorMenu sinifinin method gerceklemesi.
 */

#include "InstructorMenu.h"
#include "Course.h"
#include "Department.h"
#include "Exam.h"
#include "Homework.h"
#include "Instructor.h"
#include "LetterGrading.h"
#include "PassFailGrading.h"
#include "Project.h"
#include "SystemException.h"
#include <cstddef>
#include <iostream>
#include <limits>
#include <memory>
#include <vector>

InstructorMenu::InstructorMenu(Instructor& instructor) : instructor(instructor) {}

void InstructorMenu::display(Department& dept) {
    while (true) {
        std::cout << "\n--- Ogretim Elemani Menusu (" << instructor.getTitle() << " "
                  << instructor.getName() << ") ---\n"
                  << "1. Derslerimi goster\n2. Degerlendirme ekle\n"
                  << "3. Notlandirma politikasini degistir\n4. Not girisini baslat\n"
                  << "5. Not gir\n6. Notlari kesinlestir\n7. Not listesini goster\n"
                  << "8. Oturumu kapat\n";
        const int choice = readInt("Secim: ", 1, 8);
        if (choice == 8) {
            return;
        }
        try {
            if (choice == 1) {
                showMyCourses(dept);
                continue;
            }
            // 2-7 arasi islemlerin hepsi once yetki kontrolunden gecer
            Course& course = selectOwnCourse(dept);
            switch (choice) {
                case 2:
                    addAssessment(course);
                    break;
                case 3:
                    changePolicy(course);
                    break;
                case 4:
                    course.startGrading();
                    std::cout << "Not girisi baslatildi.\n";
                    break;
                case 5:
                    enterScore(course);
                    break;
                case 6:
                    course.finalizeGrades();
                    std::cout << "Notlar kesinlestirildi.\n";
                    break;
                case 7:
                    course.printGradeList();
                    break;
            }
        } catch (const SystemException& e) {
            std::cout << "Hata: " << e.what() << "\n";
        }
    }
}

Course& InstructorMenu::selectOwnCourse(Department& dept) const {
    const int courseID = readInt("Ders ID: ", 1, std::numeric_limits<int>::max());
    Course* course = dept.findCourse(courseID);
    if (course->getInstructor() == nullptr ||
        course->getInstructor()->getID() != instructor.getID()) {
        throw SystemException(ErrorType::PERMISSION_DENIED,
                              "Bu ders size ait degil, islem yapamazsiniz.");
    }
    return *course;
}

void InstructorMenu::showMyCourses(Department& dept) const {
    const std::vector<Course*> courses = dept.getCoursesByInstructor(instructor.getID());
    if (courses.empty()) {
        std::cout << "Uzerinize kayitli ders yok.\n";
        return;
    }
    for (std::size_t i = 0; i < courses.size(); ++i) {
        courses[i]->printProperties();
    }
}

void InstructorMenu::addAssessment(Course& course) const {
    const int type = readInt("Tur (1: Sinav, 2: Odev, 3: Proje): ", 1, 3);
    const std::string name = readLine("Ad: ");
    const double weight = readDouble("Agirlik: ");

    // unique_ptr: exception olursa nesne kendiliginden silinir, bellek sizmaz
    std::unique_ptr<Assessment> item;
    if (type == 1) {
        item.reset(new Exam(name, weight, readDouble("Baraj notu (yoksa 0): ")));
    } else if (type == 2) {
        item.reset(new Homework(name, weight, readDouble("En yuksek not (or. 10): ")));
    } else {
        item.reset(new Project(name, weight, readDouble("Bonus siniri (or. 10): ")));
    }
    course.addAssessment(item.get());
    item.release();  // ekleme basarili, sahiplik artik Course'ta
    std::cout << "Degerlendirme eklendi.\n";
}

void InstructorMenu::changePolicy(Course& course) const {
    const int type = readInt("Politika (1: Harf notu, 2: Yeterli/Yetersiz): ", 1, 2);
    std::unique_ptr<GradingPolicy> policy;
    if (type == 1) {
        policy.reset(new LetterGrading());
    } else {
        policy.reset(new PassFailGrading());
    }
    course.setPolicy(policy.get());
    policy.release();
    std::cout << "Politika guncellendi.\n";
}

void InstructorMenu::enterScore(Course& course) const {
    // Durum yanlissa kullaniciya bosuna soru sormadan uyar
    if (course.getStatus() != CourseStatus::Grading) {
        throw SystemException(ErrorType::INVALID_COURSE_STATE,
                              "Not yalnizca Grading durumunda girilebilir.");
    }
    course.printGradeList();
    const int studentID = readInt("Ogrenci No: ", 1, std::numeric_limits<int>::max());

    const std::vector<Assessment*>& items = course.getAssessments();
    for (std::size_t i = 0; i < items.size(); ++i) {
        std::cout << i + 1 << ". " << items[i]->getName()
                  << " (0 - " << items[i]->getMaxScore() << ")\n";
    }
    const int number = readInt("Degerlendirme: ", 1, static_cast<int>(items.size()));
    const double score = readDouble("Not: ");

    course.enterScore(studentID, number - 1, score);  // index 0'dan baslar
    std::cout << "Not kaydedildi.\n";
}
