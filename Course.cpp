/**
 * Dosya: Course.cpp
 * Yazar: Gökhan Çimşir
 * ID: 152120241029
 * Tarih: 26.12.2026
 * Açıklama: Course sınıfının method gerçeklemesi.
 */

#include "Course.h"

#include "Assessment.h"
#include "GradingPolicy.h"
#include "Instructor.h"
#include "Student.h"
#include "SystemException.h"

#include <cmath>
#include <cstddef>
#include <iomanip>
#include <iostream>

using namespace std;

Course::Course(int courseID, const string& name, int credits, int capacity,
               Instructor* instructor)
    : courseID(courseID), name(name), credits(credits), capacity(capacity),
      status(CourseStatus::Open), instructor(instructor), policy(nullptr) {}

Course::~Course() {
    for (size_t i = 0; i < assessments.size(); ++i) {
        delete assessments[i];
    }
    delete policy;
}

double Course::totalWeight() const {
    double total = 0.0;
    for (size_t i = 0; i < assessments.size(); ++i) {
        total += assessments[i]->getWeight();
    }
    return total;
}

void Course::requireStatus(CourseStatus expected, const string& message) const {
    if (status != expected) {
        throw SystemException(ErrorType::INVALID_COURSE_STATE, message);
    }
}

Enrollment* Course::findEnrollment(int studentID) {
    for (size_t i = 0; i < enrollments.size(); ++i) {
        if (enrollments[i].getStudent()->getID() == studentID) {
            return &enrollments[i];
        }
    }
    return nullptr;
}

void Course::addAssessment(Assessment* a) {
    requireStatus(CourseStatus::Open, "Degerlendirme yalnizca Open durumunda eklenebilir.");
    if (a == nullptr) {
        throw SystemException(ErrorType::NOT_FOUND, "Bos degerlendirme eklenemez.");
    }
    for (size_t i = 0; i < assessments.size(); ++i) {
        if (assessments[i] == a) {
            throw SystemException(ErrorType::INVALID_WEIGHT, "Bu degerlendirme zaten ekli.");
        }
    }
    // Kural 3: Ağırlık toplamı 100'ü aşamaz
    if (totalWeight() + a->getWeight() > 100.0 + 1e-6) {
        throw SystemException(ErrorType::INVALID_WEIGHT, "Toplam agirlik 100'u asamaz.");
    }
    assessments.push_back(a);
}

void Course::setPolicy(GradingPolicy* p) {
    requireStatus(CourseStatus::Open, "Politika yalnizca Open durumunda degistirilebilir.");
    if (p == nullptr) {
        throw SystemException(ErrorType::NOT_FOUND, "Notlandirma politikasi bos olamaz.");
    }
    if (p != policy) {
        delete policy;  // eski stratejiyi temizle
        policy = p;
    }
}

void Course::enroll(Student* s) {
    requireStatus(CourseStatus::Open, "Bu ders su anda kayda acik degil.");
    if (s == nullptr) {
        throw SystemException(ErrorType::NOT_FOUND, "Gecersiz ogrenci.");
    }
    // Kural 1: çift kayıt ve kontenjan kontrolü
    if (findEnrollment(s->getID()) != nullptr) {
        throw SystemException(ErrorType::DUPLICATE_ENROLLMENT, "Ogrenci bu derse zaten kayitli.");
    }
    if (static_cast<int>(enrollments.size()) >= capacity) {
        throw SystemException(ErrorType::CAPACITY_FULL, "Ders kontenjani dolu.");
    }
    enrollments.push_back(Enrollment(s));
}

void Course::drop(int studentID) {
    requireStatus(CourseStatus::Open, "Ders yalnizca Open durumunda birakilabilir.");
    for (size_t i = 0; i < enrollments.size(); ++i) {
        if (enrollments[i].getStudent()->getID() == studentID) {
            enrollments.erase(enrollments.begin() + i);
            return;
        }
    }
    throw SystemException(ErrorType::NOT_FOUND, "Ogrenci bu derse kayitli degil.");
}

void Course::startGrading() {
    requireStatus(CourseStatus::Open, "Not girisi yalnizca Open durumundan baslatilabilir.");
    // Kural 3: toplam ağırlık tam 100 olmalı
    if (abs(totalWeight() - 100.0) >= 1e-6) {
        throw SystemException(ErrorType::INVALID_WEIGHT,
                              "Not girisi icin toplam agirlik 100 olmalidir.");
    }
    if (policy == nullptr) {
        throw SystemException(ErrorType::INVALID_COURSE_STATE,
                              "Once notlandirma politikasi secilmelidir.");
    }
    for (size_t i = 0; i < enrollments.size(); ++i) {
        enrollments[i].initScores(assessments.size());
    }
    status = CourseStatus::Grading;
}

void Course::enterScore(int studentID, int index, double score) {
    requireStatus(CourseStatus::Grading, "Not yalnizca Grading durumunda girilebilir.");
    Enrollment* enrollment = findEnrollment(studentID);
    if (enrollment == nullptr) {
        throw SystemException(ErrorType::NOT_FOUND, "Ogrenci bu derse kayitli degil.");
    }
    if (index < 0 || index >= static_cast<int>(assessments.size())) {
        throw SystemException(ErrorType::INVALID_SCORE, "Gecersiz degerlendirme indeksi.");
    }
    assessments[index]->validateScore(score);
    enrollment->setScore(index, score);
}

void Course::finalizeGrades() {
    requireStatus(CourseStatus::Grading, "Notlar yalnizca Grading durumunda kesinlestirilebilir.");
    for (size_t i = 0; i < enrollments.size(); ++i) {
        Enrollment& e = enrollments[i];
        const double average = e.calculateAverage(assessments);

        // Tek bir baraj bile geçilemezse öğrenci kalır
        bool passed = true;
        for (size_t j = 0; j < assessments.size(); ++j) {
            if (!assessments[j]->isPassing(e.getScore(static_cast<int>(j)))) {
                passed = false;
            }
        }
        e.setLetterGrade(policy->letterFor(average, passed));
    }
    status = CourseStatus::Finalized;
}

void Course::printGradeList() const {
    // cout ayarlarını sonradan geri yüklemek için sakla
    const ios::fmtflags oldFlags = cout.flags();
    const streamsize oldPrecision = cout.precision();
    cout << fixed << setprecision(2);

    cout << "\n--- " << name << " Not Listesi ---\n";
    cout << left << setw(8) << "No" << "| " << setw(20) << "Ad Soyad";
    for (size_t j = 0; j < assessments.size(); ++j) {
        cout << "| " << setw(10) << assessments[j]->getName();
    }
    cout << "| " << setw(9) << "Ortalama" << "| Harf\n";

    for (size_t i = 0; i < enrollments.size(); ++i) {
        const Enrollment& e = enrollments[i];
        cout << setw(8) << e.getStudent()->getID()
             << "| " << setw(20) << e.getStudent()->getName();
        for (size_t j = 0; j < assessments.size(); ++j) {
            if (j < e.getScores().size()) {
                cout << "| " << setw(10) << e.getScores()[j];
            } else {
                cout << "| " << setw(10) << "-";
            }
        }
        // Ortalama ve harf notu ancak kesinleştirmeden sonra belli olur
        if (status == CourseStatus::Finalized) {
            cout << "| " << setw(9) << e.getAverage() << "| " << e.getLetterGrade() << "\n";
        } else {
            cout << "| " << setw(9) << "-" << "| -\n";
        }
    }
    if (enrollments.empty()) {
        cout << "Kayitli ogrenci yok.\n";
    }

    cout.flags(oldFlags);
    cout.precision(oldPrecision);
}

void Course::printProperties() const {
    const ios::fmtflags oldFlags = cout.flags();
    const streamsize oldPrecision = cout.precision();
    cout << fixed << setprecision(2);

    const char* statusText = status == CourseStatus::Open ? "Open"
                           : status == CourseStatus::Grading ? "Grading" : "Finalized";

    cout << "[" << courseID << "] " << name
         << " | Kredi: " << credits
         << " | Durum: " << statusText
         << " | Kontenjan: " << enrollments.size() << "/" << capacity
         << " | Toplam agirlik: " << totalWeight();
    if (instructor != nullptr) {
        cout << " | Ogretim elemani: " << instructor->getName();
    }
    cout << "\n";

    cout.flags(oldFlags);
    cout.precision(oldPrecision);
}

int Course::getID() const { return courseID; }
string Course::getName() const { return name; }
int Course::getCredits() const { return credits; }
int Course::getCapacity() const { return capacity; }
CourseStatus Course::getStatus() const { return status; }
Instructor* Course::getInstructor() const { return instructor; }
const vector<Assessment*>& Course::getAssessments() const { return assessments; }
const vector<Enrollment>& Course::getEnrollments() const { return enrollments; }
GradingPolicy* Course::getPolicy() const { return policy; }
