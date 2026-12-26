/**
 * File: test_assessment.cpp
 * Author: Muntasir Adam Mohamed Adam (152120221034)
 * Date: 26.12.2026
 * Description: Tests the Assessment classes.
 */

#include <iostream>
#include <exception>
#include "Exam.h"
#include "Homework.h"
#include "Project.h"

using namespace std;

int main() {

    try {
        Exam exam("Midterm Exam", 30, 50);
        Homework homework("Homework 1", 20, 10);
        Project project("Final Project", 50, 10);

        cout << "Exam Contribution: "
             << exam.contribution(80) << endl;

        cout << "Homework Contribution: "
             << homework.contribution(8) << endl;

        cout << "Project Contribution: "
             << project.contribution(110) << endl;

        cout << "Exam Passed: "
             << exam.isPassing(80) << endl;

    }
    catch (const exception& e) {
        cout << "Error: " << e.what() << endl;
    }

    return 0;
}