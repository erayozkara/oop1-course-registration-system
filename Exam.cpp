/**
 * File: Exam.cpp
 * Author: Muntasir Adam Mohamed Adam (152120221034)
 * Date: 25.12.2026
 * Description: Implements the Exam class.
 */

#include "Exam.h"

Exam::Exam(const std::string& name, double weight, double minScore)
    : Assessment(name, weight) {

    if (minScore < 0 || minScore > 100) {
        throw SystemException(ErrorType::INVALID_SCORE,
                              "Invalid minimum passing score.");
    }

    this->minScore = minScore;
}

double Exam::getMaxScore() const {
    return 100;
}

double Exam::contribution(double score) const {
    validateScore(score);
    return (score / getMaxScore()) * getWeight();
}

bool Exam::isPassing(double score) const {
    validateScore(score);
    return score >= minScore;
}