/**
 * Dosya: tests/test_department_enrollment.cpp
 * Yazar: Eray Ozkara (152120231109)
 * Tarih: 25.12.2026
 * Aciklama: Department ve Enrollment siniflari icin birim testleri.
 */

#include "Course.h"
#include "Department.h"
#include "Enrollment.h"
#include "Exam.h"
#include "Homework.h"
#include "Instructor.h"
#include "LetterGrading.h"
#include "Project.h"
#include "Student.h"
#include "SystemException.h"
#include <cassert>
#include <cmath>
#include <iostream>
#include <limits>
#include <vector>

using namespace std;

static bool approxEqual(double a, double b) {
    return fabs(a - b) < 1e-6;
}

int main() {
    cout << "=== Department & Enrollment Testleri ===\n";

    Department dept("Bilgisayar Muhendisligi");

    Instructor* inst = new Instructor(201, "Selim Yilmaz", "syilmaz", "1234", "Dr.");
    Student* s1 = new Student(1001, "Ali Kaya", "akaya", "12345", 10);
    Student* s2 = new Student(1002, "Ayse Demir", "ademir", "12345", 30);

    dept.addUser(inst);
    dept.addUser(s1);
    dept.addUser(s2);

    // 1. Login ve template findByID testi
    User* logged = dept.login("akaya", "12345");
    assert(logged->getID() == 1001);
    assert(dept.findUser(201) == inst);
    assert(dept.findUser(999) == nullptr);
    assert(dept.getUsers().size() == 3);

    bool duplicateUserCaught = false;
    try {
        dept.addUser(s1);
    } catch (const SystemException& e) {
        duplicateUserCaught = (e.getType() == ErrorType::DUPLICATE_ENROLLMENT);
    }
    assert(duplicateUserCaught);
    assert(dept.getUsers().size() == 3);

    bool authFailed = false;
    try {
        dept.login("akaya", "yanlis");
    } catch (const SystemException& e) {
        authFailed = (e.getType() == ErrorType::AUTH_FAILED);
    }
    assert(authFailed);
    cout << "[PASS] Login ve template arama\n";

    // 2. Kredi siniri ve cift kayit testleri
    Course* c1 = new Course(101, "OOP I", 6, 1, inst);
    Course* c2 = new Course(102, "Veri Yapilari", 5, 3, inst);
    c1->setPolicy(new LetterGrading());
    c2->setPolicy(new LetterGrading());
    dept.addCourse(c1);
    dept.addCourse(c2);

    dept.enroll(s1, 101);
    assert(dept.totalCredits(1001) == 6);

    bool dupCaught = false;
    try {
        dept.enroll(s1, 101);
    } catch (const SystemException& e) {
        dupCaught = (e.getType() == ErrorType::DUPLICATE_ENROLLMENT);
    }
    assert(dupCaught);

    bool creditCaught = false;
    try {
        dept.enroll(s1, 102); // 6 + 5 = 11 > 10
    } catch (const SystemException& e) {
        creditCaught = (e.getType() == ErrorType::CREDIT_LIMIT_EXCEEDED);
    }
    assert(creditCaught);
    assert(dept.totalCredits(1001) == 6);
    cout << "[PASS] Kayit, cift kayit engeli ve kredi siniri\n";

    // Kapasite doldugunda kayit ve kredi bilgisi degismemeli
    bool capacityCaught = false;
    try {
        dept.enroll(s2, 101);
    } catch (const SystemException& e) {
        capacityCaught = (e.getType() == ErrorType::CAPACITY_FULL);
    }
    assert(capacityCaught);
    assert(c1->getEnrollments().size() == 1);
    assert(dept.totalCredits(1002) == 0);

    assert(dept.getCoursesByInstructor(201).size() == 2);
    assert(dept.getCoursesByInstructor(999).empty());
    assert(dept.getCoursesOfStudent(1001).size() == 1);
    assert(dept.getCoursesOfStudent(1001)[0] == c1);
    assert(dept.getCoursesOfStudent(1002).empty());

    // Derse ait olmayan ogrenci kabul edilmemeli
    Student outsider(1003, "Test", "test", "12345", 30);
    bool outsiderCaught = false;
    try {
        dept.enroll(&outsider, 102);
    } catch (const SystemException& e) {
        outsiderCaught = (e.getType() == ErrorType::NOT_FOUND);
    }
    assert(outsiderCaught);
    assert(c2->getEnrollments().empty());

    bool nullStudentCaught = false;
    try {
        dept.enroll(nullptr, 102);
    } catch (const SystemException& e) {
        nullStudentCaught = (e.getType() == ErrorType::NOT_FOUND);
    }
    assert(nullStudentCaught);
    assert(c2->getEnrollments().empty());

    // Open disi derse kayit yapilmamali
    c2->addAssessment(new Exam("Vize", 30.0, 0.0));
    c2->addAssessment(new Homework("Odev", 20.0, 10.0));
    c2->addAssessment(new Exam("Final", 50.0, 40.0));
    dept.enroll(s2, 102);
    c2->startGrading();
    bool stateCaught = false;
    try {
        dept.enroll(s1, 102);
    } catch (const SystemException& e) {
        stateCaught = (e.getType() == ErrorType::INVALID_COURSE_STATE);
    }
    assert(stateCaught);
    assert(c2->getEnrollments().size() == 1);
    assert(dept.totalCredits(1001) == 6);
    cout << "[PASS] Kapasite, ders listeleri ve kayit durumu\n";

    c1->drop(1001);
    assert(dept.totalCredits(1001) == 0);
    assert(dept.getCoursesOfStudent(1001).empty());

    // 3. Olmayan ders testi
    bool notFoundCaught = false;
    try {
        dept.findCourse(999);
    } catch (const SystemException& e) {
        notFoundCaught = (e.getType() == ErrorType::NOT_FOUND);
    }
    assert(notFoundCaught);
    cout << "[PASS] Olmayan ders exception testi\n";

    // 4. Enrollment ortalama, girilmemis not = 0 ve 100 tavani testi
    Exam eMid("Midterm", 30.0, 0.0);
    Homework eHw("Homework", 20.0, 10.0);
    Exam eFin("Final", 50.0, 40.0);
    vector<Assessment*> examList;
    examList.push_back(&eMid);
    examList.push_back(&eHw);
    examList.push_back(&eFin);

    Enrollment en(s2, examList.size());
    en.setScore(0, 70.0);
    en.setScore(1, 8.0);
    en.setScore(2, 60.0);
    assert(approxEqual(en.calculateAverage(examList), 67.00));

    // Final notu girilmedi (0 sayilir): 21 + 16 + 0 = 37
    Enrollment enMissing(s2, examList.size());
    enMissing.setScore(0, 70.0);
    enMissing.setScore(1, 8.0);
    assert(approxEqual(enMissing.calculateAverage(examList), 37.00));

    en.setLetterGrade("DC");
    assert(en.getLetterGrade() == "DC");
    assert(en.getStudent() == s2);
    en.initScores(4);
    assert(en.getScores().size() == 4);
    assert(en.getScore(0) == 0.0);
    assert(en.getAverage() == 0.0);
    assert(en.getLetterGrade().empty());

    // Proje bonusu ile toplam 100 ustu -> 100.00 tavan
    Project p1("Proje", 100.0, 10.0);
    vector<Assessment*> bonusList;
    bonusList.push_back(&p1);
    Enrollment enBonus(s2, 1);
    enBonus.setScore(0, 110.0);
    assert(approxEqual(enBonus.calculateAverage(bonusList), 100.00));
    cout << "[PASS] Ortalama, girilmemis not ve 100 tavani\n";

    // 5. Yuvarlama ve gecersiz not sinirlari
    enBonus.setScore(0, 1.005);
    assert(approxEqual(enBonus.calculateAverage(bonusList), 1.01));
    enBonus.setScore(0, 89.995);
    assert(approxEqual(enBonus.calculateAverage(bonusList), 90.00));
    enBonus.setScore(0, 89.994);
    assert(approxEqual(enBonus.calculateAverage(bonusList), 89.99));
    enBonus.setScore(0, -0.0);
    assert(!signbit(enBonus.calculateAverage(bonusList)));

    double invalidScores[] = {-1.0, numeric_limits<double>::infinity(),
                              numeric_limits<double>::quiet_NaN()};
    for (size_t i = 0; i < 3; ++i) {
        bool scoreCaught = false;
        try {
            enBonus.setScore(0, invalidScores[i]);
        } catch (const SystemException& e) {
            scoreCaught = (e.getType() == ErrorType::INVALID_SCORE);
        }
        assert(scoreCaught);
        assert(enBonus.getScore(0) == 0.0);
    }

    bool indexCaught = false;
    try {
        enBonus.setScore(-1, 50.0);
    } catch (const SystemException& e) {
        indexCaught = (e.getType() == ErrorType::INVALID_SCORE);
    }
    assert(indexCaught);

    // Ust siniri Assessment bilir; ortalama gecersiz notla degismemeli
    enBonus.setScore(0, 111.0);
    bool upperCaught = false;
    try {
        enBonus.calculateAverage(bonusList);
    } catch (const SystemException& e) {
        upperCaught = (e.getType() == ErrorType::INVALID_SCORE);
    }
    assert(upperCaught);
    assert(enBonus.getAverage() == 0.0);

    vector<Assessment*> nullList(1, nullptr);
    bool nullAssessmentCaught = false;
    try {
        enBonus.calculateAverage(nullList);
    } catch (const SystemException& e) {
        nullAssessmentCaught = (e.getType() == ErrorType::NOT_FOUND);
    }
    assert(nullAssessmentCaught);
    assert(enBonus.getAverage() == 0.0);

    bool nullCaught = false;
    try {
        Enrollment invalid(nullptr, 1);
    } catch (const SystemException& e) {
        nullCaught = (e.getType() == ErrorType::NOT_FOUND);
    }
    assert(nullCaught);
    cout << "[PASS] Yuvarlama, indeks ve gecersiz notlar\n";

    cout << "Tum testler basariyla gecti.\n";
    return 0;
}