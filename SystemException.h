/**
 * File: SystemException.h
 * Author: Muntasir Adam Mohamed Adam (152120221034)
 * Date: 25.12.2026
 * Description: Defines custom exceptions for the system.
 */

#ifndef SYSTEMEXCEPTION_H
#define SYSTEMEXCEPTION_H

#include <stdexcept>
#include <string>

enum class ErrorType {
    INVALID_SCORE,
    CAPACITY_FULL,
    DUPLICATE_ENROLLMENT,
    CREDIT_LIMIT_EXCEEDED,
    INVALID_WEIGHT,
    INVALID_COURSE_STATE,
    NOT_FOUND,
    AUTH_FAILED,
    PERMISSION_DENIED
};

class SystemException : public std::runtime_error {
private:
    ErrorType type;

public:
    SystemException(ErrorType type, const std::string& message);

    ErrorType getType() const;
};

#endif