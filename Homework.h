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
    double maxScore;

public:
    Homework(const std::string& name, double weight, double maxScore);

    double getMaxScore() const override;

    double contribution(double score) const override;
};

#endif