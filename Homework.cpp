
/**
 * File: Homework.cpp
 * Author: Muntasir Adam Mohamed Adam (152120221034)
 * Date: 26.12.2026
 * Description: Implements the Homework class.
 */

#include "Homework.h"
#include <cmath>

Homework::Homework(const std::string& name, double weight,
                   double maxScore)
    : Assessment(name, weight) {

    if (!std::isfinite(maxScore) || maxScore <= 0) {
        throw SystemException(ErrorType::INVALID_SCORE,
                              "Maximum score must be greater than zero.");
    }

    this->maxScore = maxScore;
}

double Homework::getMaxScore() const {
    return maxScore;
}

double Homework::contribution(double score) const {
    validateScore(score);
    return getWeight() * score / maxScore;
}
