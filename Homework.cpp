/**
 * File: Homework.cpp
 * Author: Muntasir Adam Mohamed Adam (152120221034)
 * Date: 25.12.2026
 * Description: Implements the Homework class.
 */

#include "Homework.h"

Homework::Homework(const std::string& name, double weight,
                   double minScore, double bonusLimit)
    : Assessment(name, weight) {

    if (minScore < 0 || minScore > 100 ||
        bonusLimit < 0 || bonusLimit > 100) {
        throw SystemException(ErrorType::INVALID_SCORE,
                              "Invalid homework settings.");
    }

    this->minScore = minScore;
    this->bonusLimit = bonusLimit;
}

double Homework::getMaxScore() const {
    return 100;
}

double Homework::contribution(double score) const {
    validateScore(score);

    double finalScore = score + bonusLimit;

    if (finalScore > 100) {
        finalScore = 100;
    }

    return (finalScore / getMaxScore()) * getWeight();
}

bool Homework::isPassing(double score) const {
    validateScore(score);

    return score >= minScore;
}