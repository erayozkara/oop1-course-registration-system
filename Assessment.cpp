
/**
 * File: Assessment.cpp
 * Author: Muntasir Adam Mohamed Adam (152120221034)
 * Date: 26.12.2026
 * Description: Implements the Assessment class.
 */

#include "Assessment.h"
#include <cmath>

Assessment::Assessment(const std::string& name, double weight) {
    if (!std::isfinite(weight) || weight <= 0) {
        throw SystemException(ErrorType::INVALID_WEIGHT,
                              "Weight must be greater than zero.");
    }

    this->name = name;
    this->weight = weight;
}

Assessment::~Assessment() {
}

std::string Assessment::getName() const {
    return name;
}

double Assessment::getWeight() const {
    return weight;
}

void Assessment::validateScore(double score) const {
    if (!std::isfinite(score) || score < 0 || score > getMaxScore()) {
        throw SystemException(ErrorType::INVALID_SCORE,
                              "Invalid score.");
    }
}

bool Assessment::isPassing(double /*score*/) const {
    return true;
}
