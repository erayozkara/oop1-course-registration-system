/**
 * Dosya: Department.h
 * Yazar: Eray Ozkara (152120231109)
 * Tarih: 25.12.2026
 * Aciklama: Bolumdeki kullanici ve dersleri yonetir, giris ve kredi kontrollu kayit islemlerini yapar.
 */

#ifndef DEPARTMENT_H
#define DEPARTMENT_H

#include <cstddef>
#include <string>
#include <vector>

class User;
class Course;
class Student;

class Department {
private:
    std::string name;
    std::vector<User*> users;
    std::vector<Course*> courses;

public:
    explicit Department(const std::string& name);
    ~Department();

    // Pointer tuttugu icin yanlis kopyalamada double-free olmasin
    Department(const Department&) = delete;
    Department& operator=(const Department&) = delete;

    // Template arama: getID() methodu olan herhangi bir nesne vektorunde arama yapar
    template <typename T>
    static T* findByID(const std::vector<T*>& items, int id) {
        for (std::size_t i = 0; i < items.size(); ++i) {
            if (items[i] != nullptr && items[i]->getID() == id) {
                return items[i];
            }
        }
        return nullptr;
    }

    // Temel UML metodlari
    User* login(const std::string& user, const std::string& pass) const;
    Course* findCourse(int courseID) const;
    void enroll(Student* s, int courseID);
    int totalCredits(int studentID) const;

    // Veri ekleme ve menu entegrasyonu icin yardimci metodlar
    // Basarili eklemede nesnenin sahipligi Department'a gecer.
    void addUser(User* u);
    void addCourse(Course* c);
    User* findUser(int userID) const;
    void listCourses() const;
    std::vector<Course*> getCoursesByInstructor(int instructorID) const;
    std::vector<Course*> getCoursesOfStudent(int studentID) const;

    std::string getName() const;
    const std::vector<User*>& getUsers() const;
    const std::vector<Course*>& getCourses() const;
};

#endif
