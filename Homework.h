/**
 * File: Homework.h
 * Author: Muntasir Adam Mohamed Adam (152120221034)
 * Date: 25.12.2026
 * Description: Represents a homework assessment.
 */

#ifndef HOMEWORK_H
#define HOMEWORK_H

#include "Assessment.h"

class Homework : public Assessment {
private:
    double minScore;
    double bonusLimit;

public:
    Homework(const std::string& name, double weight,
             double minScore, double bonusLimit);

    double getMaxScore() const override;

    double contribution(double score) const override;

    bool isPassing(double score) const override;
};

#endif