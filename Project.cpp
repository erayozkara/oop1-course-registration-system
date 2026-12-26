
/**
 * File: Project.cpp
 * Author: Muntasir Adam Mohamed Adam (152120221034)
 * Date: 26.12.2026
 * Description: Implements the Project class.
 */

#include "Project.h"
#include <cmath>

Project::Project(const std::string& name, double weight, double bonusLimit)
    : Assessment(name, weight) {

    if (!std::isfinite(bonusLimit) || bonusLimit < 0) {
        throw SystemException(ErrorType::INVALID_SCORE,
                              "Bonus limit cannot be negative.");
    }

    this->bonusLimit = bonusLimit;
}

double Project::getMaxScore() const {
    return 100.0 + bonusLimit;
}

double Project::contribution(double score) const {
    validateScore(score);
    return getWeight() * score / 100.0;
}
