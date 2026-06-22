#include "FileManager.h"

#include <fstream>
#include <sstream>

FileManager::FileManager(const std::string& filePath) : filePath_(filePath) {}

bool FileManager::loadCustomers(std::vector<Customer>& customers,
                                int& nextAccountNumber) const {
    std::ifstream input(filePath_);
    if (!input.is_open()) {
        nextAccountNumber = 1001;
        return true;
    }

    customers.clear();

    std::string line;
    if (!std::getline(input, line)) {
        nextAccountNumber = 1001;
        return true;
    }

    try {
        nextAccountNumber = std::stoi(line);
    } catch (const std::exception&) {
        return false;
    }

    while (std::getline(input, line)) {
        if (line.empty()) {
            continue;
        }

        try {
            customers.push_back(Customer::deserialize(line));
        } catch (const std::exception&) {
            return false;
        }
    }

    return true;
}

bool FileManager::saveCustomers(const std::vector<Customer>& customers,
                                int nextAccountNumber) const {
    std::ofstream output(filePath_, std::ios::trunc);
    if (!output.is_open()) {
        return false;
    }

    output << nextAccountNumber << '\n';
    for (const Customer& customer : customers) {
        output << customer.serialize() << '\n';
    }

    return static_cast<bool>(output);
}

const std::string& FileManager::getFilePath() const {
    return filePath_;
}
