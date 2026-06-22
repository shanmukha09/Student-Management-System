#include "SecurityUtils.h"

#include <functional>
#include <sstream>

namespace SecurityUtils {
namespace {
constexpr int kMinPinLength = 4;
constexpr int kMaxPinLength = 6;

std::string toHexDigest(const std::size_t value) {
    std::ostringstream stream;
    stream << std::hex << value;
    return stream.str();
}
}  // namespace

std::string hashPin(const std::string& pin) {
    const std::hash<std::string> hasher;
    return toHexDigest(hasher(pin));
}

bool verifyPin(const std::string& pin, const std::string& storedHash) {
    return hashPin(pin) == storedHash;
}

bool isValidPin(const std::string& pin) {
    if (pin.size() < kMinPinLength || pin.size() > kMaxPinLength) {
        return false;
    }

    for (char ch : pin) {
        if (ch < '0' || ch > '9') {
            return false;
        }
    }

    return true;
}
}  // namespace SecurityUtils
