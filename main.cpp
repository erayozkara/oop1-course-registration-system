/**
 * Dosya: main.cpp
 * Yazar: Eray Ozkara (152120231109)
 * Tarih: 25.12.2026
 * Aciklama: Ornek verileri olusturur ve ana menuyu baslatir.
 */

#include "Course.h"
#include "Department.h"
#include "Exam.h"
#include "Homework.h"
#include "Instructor.h"
#include "LetterGrading.h"
#include "MainMenu.h"
#include "PassFailGrading.h"
#include "Project.h"
#include "Student.h"
#include "SystemException.h"
#include <iostream>

using namespace std;

int main() {
    Department dept("Bilgisayar Muhendisligi");

    try {
        // En az 2 ogretim elemani
        Instructor* h1 = new Instructor(201, "Selim Yilmaz", "syilmaz", "1234", "Dr.");
        dept.addUser(h1);
        Instructor* h2 = new Instructor(202, "Aylin Kaya", "akaya_hoca", "1234", "Prof. Dr.");
        dept.addUser(h2);

        // En az 5 ogrenci
        Student* s1 = new Student(1001, "Ali Kaya", "akaya", "12345", 30);
        dept.addUser(s1);
        Student* s2 = new Student(1002, "Ayse Demir", "ademir", "12345", 30);
        dept.addUser(s2);
        Student* s3 = new Student(1003, "Mehmet Ozturk", "mozturk", "12345", 10); // kredi siniri demosu icin dusuk
        dept.addUser(s3);
        Student* s4 = new Student(1004, "Zeynep Celik", "zcelik", "12345", 30);
        dept.addUser(s4);
        Student* s5 = new Student(1005, "Emre Sahin", "esahin", "12345", 30);
        dept.addUser(s5);

        // Ders 101: Finalized (LetterGrading, Exam + Homework + Exam) - Yonerge ornek notlari
        Course* c101 = new Course(101, "Nesne Tabanli Programlama I", 4, 3, h1);
        dept.addCourse(c101);
        c101->setPolicy(new LetterGrading());
        c101->addAssessment(new Exam("Vize", 30.0, 0.0));
        c101->addAssessment(new Homework("Odev", 20.0, 10.0));
        c101->addAssessment(new Exam("Final", 50.0, 40.0));

        dept.enroll(s1, 101);
        dept.enroll(s2, 101);
        c101->startGrading();
        // Ali: 70, 8, 60 -> 67.00 DC
        c101->enterScore(1001, 0, 70.0);
        c101->enterScore(1001, 1, 8.0);
        c101->enterScore(1001, 2, 60.0);
        // Ayse: 85, 10, 35 -> 63.00 FF (Final baraji 40 alti)
        c101->enterScore(1002, 0, 85.0);
        c101->enterScore(1002, 1, 10.0);
        c101->enterScore(1002, 2, 35.0);
        c101->finalizeGrades();

        // Ders 102: Open (LetterGrading, 1 kisilik bos yer - kayit ve kontenjan demosu icin)
        Course* c102 = new Course(102, "Veri Yapilari", 4, 2, h1);
        dept.addCourse(c102);
        c102->setPolicy(new LetterGrading());
        c102->addAssessment(new Exam("Vize", 30.0, 0.0));
        c102->addAssessment(new Project("Proje", 30.0, 10.0));
        c102->addAssessment(new Exam("Final", 40.0, 40.0));

        dept.enroll(s4, 102);

        // Ders 103: Grading (PassFailGrading, YT/YZ ve canli not girisi demosu icin)
        Course* c103 = new Course(103, "Muhendislik Etigi", 3, 4, h2);
        dept.addCourse(c103);
        c103->setPolicy(new PassFailGrading());
        c103->addAssessment(new Homework("Quiz", 20.0, 10.0));
        c103->addAssessment(new Project("Proje", 40.0, 10.0));
        c103->addAssessment(new Exam("Final", 40.0, 35.0));

        dept.enroll(s3, 103);
        dept.enroll(s5, 103);
        c103->startGrading();
        c103->enterScore(1003, 0, 8.0);
        c103->enterScore(1003, 1, 85.0);
        c103->enterScore(1003, 2, 70.0);
        c103->enterScore(1005, 0, 6.0);
        c103->enterScore(1005, 1, 60.0);
        c103->enterScore(1005, 2, 30.0);

        // Ders 104: Open (LetterGrading, Mehmet 8/10 kredide -> 102'ye kayit denemesinde kredi hatasi)
        Course* c104 = new Course(104, "Ayrik Matematik", 5, 4, h2);
        dept.addCourse(c104);
        c104->setPolicy(new LetterGrading());
        c104->addAssessment(new Exam("Vize", 30.0, 0.0));
        c104->addAssessment(new Homework("Odev", 20.0, 10.0));
        c104->addAssessment(new Project("Proje", 50.0, 10.0));

        dept.enroll(s3, 104);
    } catch (const SystemException& e) {
        cerr << "Baslangic verisi hatasi: " << e.what() << "\n";
        return 1;
    }

    MainMenu mainMenu;
    mainMenu.display(dept);
    return 0;
}
