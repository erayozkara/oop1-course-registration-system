/**
 * Dosya: InstructorMenu.h
 * Yazar: Ahmet Faruk Tulumen (152120231124)
 * Tarih: 26.12.2026
 * Aciklama: Ogretim elemani islemleri menusu.
 */

#ifndef INSTRUCTORMENU_H
#define INSTRUCTORMENU_H

#include "Menu.h"

class Course;
class Instructor;

class InstructorMenu : public Menu {
private:
    Instructor& instructor;

    // Ders ID sorar; ders bu hocanin degilse PERMISSION_DENIED firlatir
    Course& selectOwnCourse(Department& dept) const;
    void showMyCourses(Department& dept) const;
    void addAssessment(Course& course) const;
    void changePolicy(Course& course) const;
    void enterScore(Course& course) const;

public:
    explicit InstructorMenu(Instructor& instructor);
    void display(Department& dept) override;
};

#endif
