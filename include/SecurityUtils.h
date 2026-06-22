#ifndef SECURITY_UTILS_H
#define SECURITY_UTILS_H

#include <string>

namespace SecurityUtils {
    std::string hashPin(const std::string& pin);
    bool verifyPin(const std::string& pin, const std::string& storedHash);
    bool isValidPin(const std::string& pin);
}

#endif
