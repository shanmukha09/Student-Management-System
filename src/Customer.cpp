#include "Customer.h"

#include <sstream>
#include <stdexcept>
#include <vector>

namespace {
constexpr char kFieldDelimiter = '|';

std::string escapeField(const std::string& value) {
    std::string escaped;
    escaped.reserve(value.size());

    for (char ch : value) {
        if (ch == '\\' || ch == kFieldDelimiter) {
            escaped.push_back('\\');
        }
        escaped.push_back(ch);
    }

    return escaped;
}

std::string unescapeField(const std::string& value) {
    std::string unescaped;
    unescaped.reserve(value.size());

    for (std::size_t i = 0; i < value.size(); ++i) {
        if (value[i] == '\\' && i + 1 < value.size()) {
            unescaped.push_back(value[++i]);
        } else {
            unescaped.push_back(value[i]);
        }
    }

    return unescaped;
}

std::vector<std::string> splitFields(const std::string& line) {
    std::vector<std::string> fields;
    std::string current;

    for (std::size_t i = 0; i < line.size(); ++i) {
        if (line[i] == '\\' && i + 1 < line.size()) {
            current.push_back(line[++i]);
            continue;
        }

        if (line[i] == kFieldDelimiter) {
            fields.push_back(current);
            current.clear();
            continue;
        }

        current.push_back(line[i]);
    }

    fields.push_back(current);
    return fields;
}
}  // namespace

Customer::Customer()
    : accountNumber_(0), name_(), balance_(0.0), pinHash_() {}

Customer::Customer(int accountNumber, const std::string& name, double balance,
                   const std::string& pinHash)
    : accountNumber_(accountNumber),
      name_(name),
      balance_(balance),
      pinHash_(pinHash) {}

int Customer::getAccountNumber() const {
    return accountNumber_;
}

const std::string& Customer::getName() const {
    return name_;
}

double Customer::getBalance() const {
    return balance_;
}

const std::string& Customer::getPinHash() const {
    return pinHash_;
}

void Customer::setName(const std::string& name) {
    name_ = name;
}

void Customer::setPinHash(const std::string& pinHash) {
    pinHash_ = pinHash;
}

bool Customer::deposit(double amount) {
    if (amount <= 0.0) {
        return false;
    }

    balance_ += amount;
    return true;
}

bool Customer::withdraw(double amount) {
    if (amount <= 0.0 || amount > balance_) {
        return false;
    }

    balance_ -= amount;
    return true;
}

std::string Customer::serialize() const {
    std::ostringstream stream;
    stream << accountNumber_ << kFieldDelimiter << escapeField(name_) << kFieldDelimiter
           << balance_ << kFieldDelimiter << pinHash_;
    return stream.str();
}

Customer Customer::deserialize(const std::string& line) {
    const std::vector<std::string> fields = splitFields(line);

    if (fields.size() != 4) {
        throw std::runtime_error("Invalid customer record format.");
    }

    return Customer(std::stoi(fields[0]), unescapeField(fields[1]), std::stod(fields[2]),
                    fields[3]);
}
