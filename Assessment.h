/**
 * File: Assessment.h
 * Author: Muntasir Adam Mohamed Adam (152120221034)
 * Date: 25.12.2026
 * Description: Abstract base class for assessments.
 */

#ifndef ASSESSMENT_H
#define ASSESSMENT_H

#include <string>
#include "SystemException.h"

class Assessment {
private:
    std::string name;
    double weight;

public:
    Assessment(const std::string& name, double weight);

    virtual ~Assessment();

    std::string getName() const;
    double getWeight() const;

    virtual double getMaxScore() const = 0;

    virtual void validateScore(double score) const;

    virtual double contribution(double score) const = 0;

    virtual bool isPassing(double score) const;
};

#endif