/**
 * File: Project.h
 * Author: Muntasir Adam Mohamed Adam (152120221034)
 * Date: 26.12.2026
 * Description: Represents a project assessment.
 */

#ifndef PROJECT_H
#define PROJECT_H

#include "Assessment.h"

class Project : public Assessment {
private:
    double bonusLimit;

public:
    Project(const std::string& name, double weight, double bonusLimit);

    double getMaxScore() const override;

    double contribution(double score) const override;
};

#endif