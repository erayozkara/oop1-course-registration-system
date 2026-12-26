/**
 * Dosya: Department.cpp
 * Yazar: Eray Ozkara (152120231109)
 * Tarih: 25.12.2026
 * Aciklama: Department sinifinin method gerceklemesi.
 */

#include "Department.h"
#include "Course.h"
#include "Enrollment.h"
#include "Instructor.h"
#include "Student.h"
#include "SystemException.h"
#include "User.h"
#include <iostream>

using namespace std;

Department::Department(const string& name) : name(name) {}

Department::~Department() {
    // Once User pointer'larini kullanan dersleri sil
    for (size_t i = 0; i < courses.size(); ++i) {
        delete courses[i];
    }
    courses.clear();

    for (size_t i = 0; i < users.size(); ++i) {
        delete users[i];
    }
    users.clear();
}

User* Department::login(const string& user, const string& pass) const {
    for (size_t i = 0; i < users.size(); ++i) {
        if (users[i] != nullptr && users[i]->checkAccount(user, pass)) {
            return users[i];
        }
    }
    throw SystemException(ErrorType::AUTH_FAILED, "Kullanici adi veya sifre hatali.");
}

Course* Department::findCourse(int courseID) const {
    Course* found = findByID<Course>(courses, courseID);
    if (found == nullptr) {
        throw SystemException(ErrorType::NOT_FOUND, "Belirtilen ID ile ders bulunamadi.");
    }
    return found;
}

User* Department::findUser(int userID) const {
    return findByID<User>(users, userID);
}

void Department::enroll(Student* s, int courseID) {
    if (s == nullptr || findUser(s->getID()) != s) {
        throw SystemException(ErrorType::NOT_FOUND, "Gecersiz ogrenci.");
    }

    Course* course = findCourse(courseID);

    // Kural 4: Kayit sadece ders Open iken yapilabilir
    if (course->getStatus() != CourseStatus::Open) {
        throw SystemException(ErrorType::INVALID_COURSE_STATE, "Bu ders su anda kayda acik degil.");
    }

    // Kural 1: Ayni derse ikinci kayit denemesini yakala
    const vector<Enrollment>& enrList = course->getEnrollments();
    for (size_t i = 0; i < enrList.size(); ++i) {
        if (enrList[i].getStudent() != nullptr && enrList[i].getStudent()->getID() == s->getID()) {
            throw SystemException(ErrorType::DUPLICATE_ENROLLMENT, "Ogrenci bu derse zaten kayitli.");
        }
    }

    // Kural 2: Toplam kredi maxCredits degerini asamaz
    if (totalCredits(s->getID()) + course->getCredits() > s->getMaxCredits()) {
        throw SystemException(ErrorType::CREDIT_LIMIT_EXCEEDED, "Maksimum kredi siniri asiliyor.");
    }

    // Kapasite kontrolu ve ekleme Course icinde yapilir
    course->enroll(s);
}

int Department::totalCredits(int studentID) const {
    int sum = 0;
    for (size_t i = 0; i < courses.size(); ++i) {
        if (courses[i] == nullptr) {
            continue;
        }
        const vector<Enrollment>& enrList = courses[i]->getEnrollments();
        for (size_t j = 0; j < enrList.size(); ++j) {
            if (enrList[j].getStudent() != nullptr && enrList[j].getStudent()->getID() == studentID) {
                sum += courses[i]->getCredits();
                break; // ayni dersi bir kez say
            }
        }
    }
    return sum;
}

void Department::addUser(User* u) {
    if (u == nullptr) {
        throw SystemException(ErrorType::NOT_FOUND, "Bos kullanici eklenemez.");
    }
    if (findByID<User>(users, u->getID()) != nullptr) {
        throw SystemException(ErrorType::DUPLICATE_ENROLLMENT, "Bu ID ile kayitli kullanici zaten var.");
    }
    users.push_back(u);
}

void Department::addCourse(Course* c) {
    if (c == nullptr) {
        throw SystemException(ErrorType::NOT_FOUND, "Bos ders eklenemez.");
    }
    if (findByID<Course>(courses, c->getID()) != nullptr) {
        throw SystemException(ErrorType::DUPLICATE_ENROLLMENT, "Bu ID ile kayitli ders zaten var.");
    }
    courses.push_back(c);
}

void Department::listCourses() const {
    if (courses.empty()) {
        cout << "Bolumde henuz acilmis ders yok.\n";
        return;
    }
    cout << "\n--- " << name << " Ders Listesi ---\n";
    for (size_t i = 0; i < courses.size(); ++i) {
        if (courses[i] != nullptr) {
            courses[i]->printProperties();
        }
    }
}

vector<Course*> Department::getCoursesByInstructor(int instructorID) const {
    vector<Course*> result;
    for (size_t i = 0; i < courses.size(); ++i) {
        if (courses[i] != nullptr &&
            courses[i]->getInstructor() != nullptr &&
            courses[i]->getInstructor()->getID() == instructorID) {
            result.push_back(courses[i]);
        }
    }
    return result;
}

vector<Course*> Department::getCoursesOfStudent(int studentID) const {
    vector<Course*> result;
    for (size_t i = 0; i < courses.size(); ++i) {
        if (courses[i] == nullptr) {
            continue;
        }
        const vector<Enrollment>& enrList = courses[i]->getEnrollments();
        for (size_t j = 0; j < enrList.size(); ++j) {
            if (enrList[j].getStudent() != nullptr && enrList[j].getStudent()->getID() == studentID) {
                result.push_back(courses[i]);
                break;
            }
        }
    }
    return result;
}

string Department::getName() const {
    return name;
}

const vector<User*>& Department::getUsers() const {
    return users;
}

const vector<Course*>& Department::getCourses() const {
    return courses;
}
