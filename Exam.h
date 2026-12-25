/**
 * File: Exam.h
 * Author: Muntasir Adam Mohamed Adam (152120221034)
 * Date: 25.12.2026
 * Description: Represents an exam assessment.
 */

#ifndef EXAM_H
#define EXAM_H

#include "Assessment.h"

class Exam : public Assessment {
private:
    double minScore;

public:
    Exam(const std::string& name, double weight, double minScore);

    double getMaxScore() const override;

    double contribution(double score) const override;

    bool isPassing(double score) const override;
};

#endif