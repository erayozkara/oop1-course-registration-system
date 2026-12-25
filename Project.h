/**
 * File: Project.h
 * Author: Muntasir Adam Mohamed Adam (152120221034)
 * Date: 25.12.2026
 * Description: Represents a project assessment.
 */

#ifndef PROJECT_H
#define PROJECT_H

#include "Assessment.h"

class Project : public Assessment {
private:
    double minScore;

public:
    Project(const std::string& name, double weight, double minScore);

    double getMaxScore() const override;

    double contribution(double score) const override;

    bool isPassing(double score) const override;
};

#endif