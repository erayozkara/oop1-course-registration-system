/**
 * Dosya: tests/test_course_policy.cpp
 * Yazar: Gökhan Çimşir
 * ID: 152120241029
 * Tarih: 26.12.2026
 * Açıklama: Course ve GradingPolicy sınıfları için testler.
 */

#include "Course.h"
#include "Exam.h"
#include "Homework.h"
#include "Instructor.h"
#include "LetterGrading.h"
#include "PassFailGrading.h"
#include "Student.h"
#include "SystemException.h"

#include <cmath>
#include <functional>
#include <iostream>

using namespace std;

static int failures = 0;

static void check(bool condition, const string& title) {
    cout << (condition ? "[PASS] " : "[FAIL] ") << title << "\n";
    if (!condition) ++failures;
}

// İşlem beklenen türde SystemException fırlatıyor mu?
static bool throwsType(const function<void()>& action, ErrorType type) {
    try {
        action();
    } catch (const SystemException& e) {
        cout << "       Mesaj: " << e.what() << "\n";
        return e.getType() == type;
    }
    return false;
}

static void addStandardAssessments(Course& c) {
    c.addAssessment(new Exam("Vize", 30.0, 0.0));
    c.addAssessment(new Homework("Odev", 20.0, 10.0));
    c.addAssessment(new Exam("Final", 50.0, 40.0));
}

int main() {
    Instructor inst(201, "Selim Yilmaz", "syilmaz", "1234", "Dr.");
    Student ali(1001, "Ali Kaya", "akaya", "12345", 30);
    Student ayse(1002, "Ayse Demir", "ademir", "12345", 30);
    Student veli(1003, "Veli Can", "vcan", "12345", 30);

    // 1. Örnek senaryo (harf notu)
    Course oop(101, "OOP I", 4, 2, &inst);
    oop.setPolicy(new LetterGrading());
    addStandardAssessments(oop);
    oop.enroll(&ali);

    check(throwsType([&] { oop.enroll(&ali); }, ErrorType::DUPLICATE_ENROLLMENT),
          "Cift kayit reddi");
    oop.enroll(&ayse);
    check(throwsType([&] { oop.enroll(&veli); }, ErrorType::CAPACITY_FULL),
          "Kapasite asimi reddi");
    check(throwsType([&] { oop.enterScore(1001, 0, 50.0); }, ErrorType::INVALID_COURSE_STATE),
          "Open durumunda not girisi reddi");

    oop.startGrading();
    oop.enterScore(1001, 0, 70.0);
    oop.enterScore(1001, 1, 8.0);
    oop.enterScore(1001, 2, 60.0);
    oop.enterScore(1002, 0, 85.0);
    oop.enterScore(1002, 1, 10.0);
    oop.enterScore(1002, 2, 35.0);
    check(throwsType([&] { oop.enterScore(1001, 1, 11.0); }, ErrorType::INVALID_SCORE),
          "Maksimumu asan not reddi");
    oop.finalizeGrades();

    const Enrollment& a = oop.getEnrollments()[0];
    const Enrollment& b = oop.getEnrollments()[1];
    check(fabs(a.getAverage() - 67.0) < 1e-6 && a.getLetterGrade() == "DC", "Ali 67.00 DC");
    check(fabs(b.getAverage() - 63.0) < 1e-6 && b.getLetterGrade() == "FF", "Ayse 63.00 FF");
    oop.printGradeList();

    check(throwsType([&] { oop.enroll(&veli); }, ErrorType::INVALID_COURSE_STATE),
          "Finalized sonrasi kayit reddi");
    check(throwsType([&] { oop.drop(1001); }, ErrorType::INVALID_COURSE_STATE),
          "Finalized sonrasi birakma reddi");
    check(throwsType([&] { oop.enterScore(1001, 0, 90.0); }, ErrorType::INVALID_COURSE_STATE),
          "Finalized sonrasi not girisi reddi");

    // 2. PassFailGrading
    Course etik(103, "Muhendislik Etigi", 3, 4, &inst);
    etik.setPolicy(new PassFailGrading());
    addStandardAssessments(etik);
    etik.enroll(&ali);
    etik.enroll(&ayse);
    etik.startGrading();
    etik.enterScore(1001, 0, 70.0);
    etik.enterScore(1001, 1, 8.0);
    etik.enterScore(1001, 2, 60.0);
    etik.enterScore(1002, 0, 85.0);
    etik.enterScore(1002, 1, 10.0);
    etik.enterScore(1002, 2, 35.0);
    etik.finalizeGrades();
    check(etik.getEnrollments()[0].getLetterGrade() == "YT", "Ali YT");
    check(etik.getEnrollments()[1].getLetterGrade() == "YZ", "Ayse YZ (baraj)");

    // 3. Ağırlık kuralları ve ders bırakma
    Course vy(102, "Veri Yapilari", 4, 2, &inst);
    vy.setPolicy(new LetterGrading());
    vy.addAssessment(new Exam("Vize", 60.0, 0.0));

    Exam* extra = new Exam("Fazla", 50.0, 0.0);
    check(throwsType([&] { vy.addAssessment(extra); }, ErrorType::INVALID_WEIGHT),
          "Agirlik > 100 reddi");
    delete extra;  // eklenemediği için sahiplik bizde
    check(vy.getAssessments().size() == 1, "Reddedilen degerlendirme eklenmedi");
    check(throwsType([&] { vy.startGrading(); }, ErrorType::INVALID_WEIGHT),
          "Agirlik < 100 iken startGrading reddi");
    check(vy.getStatus() == CourseStatus::Open, "Ders Open kaldi");

    vy.enroll(&ali);
    vy.drop(1001);
    check(vy.getEnrollments().empty(), "Ders birakma");
    check(throwsType([&] { vy.drop(1001); }, ErrorType::NOT_FOUND),
          "Kayitli olmayan ogrenciyi birakma reddi");

    // 4. Harf tablosu sınırları
    LetterGrading letter;
    check(letter.letterFor(90.0, true) == "AA" && letter.letterFor(89.99, true) == "BA" &&
          letter.letterFor(50.0, true) == "FD" && letter.letterFor(49.99, true) == "FF",
          "Harf sinirlari");

    cout << (failures == 0 ? "Tum testler gecti.\n" : "Basarisiz test var!\n");
    return failures == 0 ? 0 : 1;
}
