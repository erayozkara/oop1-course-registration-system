/**
 * Dosya: Enrollment.cpp
 * Yazar: Eray Ozkara (152120231109)
 * Tarih: 25.12.2026
 * Aciklama: Enrollment sinifinin method gerceklemesi.
 */

#include "Enrollment.h"
#include "Assessment.h"
#include "SystemException.h"
#include <cmath>

using namespace std;

Enrollment::Enrollment(Student* s, size_t assessmentCount)
    : student(s), scores(assessmentCount, 0.0), average(0.0), letterGrade("") {
    if (student == nullptr) {
        throw SystemException(ErrorType::NOT_FOUND, "Ogrenci bilgisi bos olamaz.");
    }
}

void Enrollment::initScores(size_t count) {
    // Girilmemis notlar 0.0 ile baslatilir
    scores.assign(count, 0.0);
    average = 0.0;
    letterGrade.clear();
}

void Enrollment::setScore(int index, double score) {
    if (index < 0 || static_cast<size_t>(index) >= scores.size()) {
        throw SystemException(ErrorType::INVALID_SCORE, "Gecersiz degerlendirme indeksi.");
    }
    // Ust sinir, ilgili Assessment tarafindan Course::enterScore icinde denetlenir
    if (!isfinite(score) || score < 0.0) {
        throw SystemException(ErrorType::INVALID_SCORE, "Not negatif veya gecersiz olamaz.");
    }
    scores[static_cast<size_t>(index)] = score;
}

double Enrollment::getScore(int index) const {
    if (index < 0 || static_cast<size_t>(index) >= scores.size()) {
        throw SystemException(ErrorType::INVALID_SCORE, "Gecersiz degerlendirme indeksi.");
    }
    return scores[static_cast<size_t>(index)];
}

double Enrollment::calculateAverage(const vector<Assessment*>& assessments) {
    double total = 0.0;

    for (size_t i = 0; i < assessments.size(); ++i) {
        if (assessments[i] == nullptr) {
            throw SystemException(ErrorType::NOT_FOUND, "Degerlendirme bilgisi bos olamaz.");
        }
        // Not girilmediyse 0 sayilir
        double sc = (i < scores.size()) ? scores[i] : 0.0;
        assessments[i]->validateScore(sc);
        total += assessments[i]->contribution(sc);
    }

    // Bonus vb. ile 100 ustune cikarsa 100'e sabitlenir
    if (total > 100.0) {
        total = 100.0;
    }

    // Harf notu 2 ondaliga yuvarlanmis ortalamaya gore verilir
    // Kayan nokta hatasi yuzunden 1.005 gibi degerlerin asagi yuvarlanmasini onle
    average = round(total * 100.0 + 1e-9) / 100.0;
    if (average == 0.0) {
        average = 0.0; // -0.00 cikmasin diye
    }
    return average;
}

void Enrollment::setLetterGrade(const string& g) {
    letterGrade = g;
}

Student* Enrollment::getStudent() const {
    return student;
}

const vector<double>& Enrollment::getScores() const {
    return scores;
}

double Enrollment::getAverage() const {
    return average;
}

string Enrollment::getLetterGrade() const {
    return letterGrade;
}
