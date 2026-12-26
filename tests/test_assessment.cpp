
/**
 * File: test_assessment.cpp
 * Author: Muntasir Adam Mohamed Adam (152120221034)
 * Date: 26.12.2026
 * Description: Tests the Assessment classes.
 */

#include <iostream>
#include <exception>
#include <cassert>
#include <limits>
#include "Exam.h"
#include "Homework.h"
#include "Project.h"

using namespace std;

template <typename Function>
bool throwsException(Function function) {
    try {
        function();
    }
    catch (...) {
        return true;
    }

    return false;
}

int main() {

    try {
        Exam exam("Midterm Exam", 30, 50);
        Homework homework("Homework 1", 20, 10);
        Project project("Final Project", 50, 10);

        assert(exam.contribution(80) == 24);
        assert(homework.contribution(8) == 16);
        assert(project.contribution(110) == 55);

        assert(exam.isPassing(80) == true);
        assert(exam.isPassing(40) == false);

        assert(throwsException([]() {
            Exam badExam("Bad Exam", 30, 110);
        }));

        assert(throwsException([]() {
            Homework badHomework("Bad Homework", 20, 0);
        }));

        assert(throwsException([]() {
            Project badProject("Bad Project", 50, -1);
        }));

        assert(throwsException([]() {
            Exam badExam("Bad Exam", 30,
                         numeric_limits<double>::quiet_NaN());
        }));

        assert(throwsException([]() {
            Homework badHomework("Bad Homework", 20,
                                 numeric_limits<double>::infinity());
        }));

        assert(throwsException([]() {
            Project badProject("Bad Project", 50,
                               numeric_limits<double>::infinity());
        }));

        assert(throwsException([]() {
            Exam badExam("Bad Exam",
                         numeric_limits<double>::quiet_NaN(), 50);
        }));

        assert(throwsException([&]() {
            exam.contribution(150);
        }));

        assert(throwsException([&]() {
            homework.contribution(-5);
        }));

        assert(throwsException([&]() {
            project.contribution(
                numeric_limits<double>::infinity());
        }));

        cout << "All tests passed!" << endl;
    }
    catch (const exception& e) {
        cout << "Unexpected error: " << e.what() << endl;
        return 1;
    }
    catch (...) {
        cout << "Unexpected error occurred." << endl;
        return 1;
    }

    return 0;
}
