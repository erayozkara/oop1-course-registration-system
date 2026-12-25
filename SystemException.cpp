/**
 * File: SystemException.cpp
 * Author: Muntasir Adam Mohamed Adam (152120221034)
 * Date: 25.12.2026
 * Description: Implements the SystemException class.
 */

#include "SystemException.h"

SystemException::SystemException(ErrorType type, const std::string& message)
    : std::runtime_error(message), type(type) {
}

ErrorType SystemException::getType() const {
    return type;
}