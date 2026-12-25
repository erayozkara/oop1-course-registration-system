/**
 * File: Project.cpp
 * Author: Muntasir Adam Mohamed Adam (152120221034)
 * Date: 25.12.2026
 * Description: Implements the Project class.
 */

#include "Project.h"

Project::Project(const std::string& name, double weight, double minScore)
    : Assessment(name, weight) {

    if (minScore < 0 || minScore > 100) {
        throw SystemException(ErrorType::INVALID_SCORE,
                              "Invalid minimum passing score.");
    }

    this->minScore = minScore;
}

double Project::getMaxScore() const {
    return 100;
}

double Project::contribution(double score) const {
    validateScore(score);
    return (score / getMaxScore()) * getWeight();
}

bool Project::isPassing(double score) const {
    validateScore(score);
    return score >= minScore;
}