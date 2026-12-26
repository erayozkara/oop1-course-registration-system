/**
 * Dosya: Course.h
 * Yazar: Gökhan Çimşir
 * ID: 152120241029
 * Tarih: 26.12.2026
 * Açıklama: Dersin yaşam döngüsünü, kayıtları ve not işlemlerini yönetir (Strategy Context).
 */

#ifndef COURSE_H
#define COURSE_H

#include <string>
#include <vector>

#include "Enrollment.h"

class Assessment;
class GradingPolicy;
class Instructor;
class Student;

// Ders durumu yalnızca ileri gider: Open -> Grading -> Finalized
enum class CourseStatus { Open, Grading, Finalized };

class Course {
private:
    int courseID;
    std::string name;
    int credits;
    int capacity;
    CourseStatus status;
    Instructor* instructor;                // sahibi Department
    std::vector<Assessment*> assessments;  // sahibi Course
    std::vector<Enrollment> enrollments;
    GradingPolicy* policy;                 // sahibi Course

    double totalWeight() const;
    void requireStatus(CourseStatus expected, const std::string& message) const;
    Enrollment* findEnrollment(int studentID);

public:
    Course(int courseID, const std::string& name, int credits, int capacity,
           Instructor* instructor);
    ~Course();

    // Pointer sahipliği olduğu için kopyalama kapalı (double delete olmasın)
    Course(const Course&) = delete;
    Course& operator=(const Course&) = delete;

    // Başarılı olursa nesnenin sahipliği Course'a geçer.
    // Exception fırlatılırsa sahiplik çağıranda kalır (delete etmelidir).
    void addAssessment(Assessment* a);
    void setPolicy(GradingPolicy* p);

    void enroll(Student* s);
    void drop(int studentID);
    void startGrading();
    void enterScore(int studentID, int index, double score);
    void finalizeGrades();

    void printGradeList() const;
    void printProperties() const;

    int getID() const;
    std::string getName() const;
    int getCredits() const;
    int getCapacity() const;
    CourseStatus getStatus() const;
    Instructor* getInstructor() const;
    const std::vector<Assessment*>& getAssessments() const;
    const std::vector<Enrollment>& getEnrollments() const;
    GradingPolicy* getPolicy() const;
};

#endif
