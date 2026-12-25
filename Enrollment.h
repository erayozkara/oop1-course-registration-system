/**
 * Dosya: Enrollment.h
 * Yazar: Eray Ozkara (152120231109)
 * Tarih: 25.12.2026
 * Aciklama: Bir ogrencinin bir derse kaydini, notlarini ve hesaplanan sonucunu tutar.
 */

#ifndef ENROLLMENT_H
#define ENROLLMENT_H

#include <cstddef>
#include <string>
#include <vector>

// Header bagimliligini azaltmak icin forward declaration
class Student;
class Assessment;

class Enrollment {
private:
    Student* student; // Sahiplik Department'a ait, burada delete edilmez
    std::vector<double> scores;
    double average;
    std::string letterGrade;

public:
    explicit Enrollment(Student* s, std::size_t assessmentCount = 0);

    // Degerlendirme sayisi kadar 0.0 baslangic notu hazirlar
    void initScores(std::size_t count);

    void setScore(int index, double score);
    double getScore(int index) const;

    // Tum degerlendirmelerin katki toplamini hesaplayip 2 ondaliga yuvarlar
    double calculateAverage(const std::vector<Assessment*>& assessments);

    void setLetterGrade(const std::string& g);

    // Rutin getter metodlari
    Student* getStudent() const;
    const std::vector<double>& getScores() const;
    double getAverage() const;
    std::string getLetterGrade() const;
};

#endif

