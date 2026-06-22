#ifndef FILE_MANAGER_H
#define FILE_MANAGER_H

#include <string>
#include <vector>

#include "Customer.h"

class FileManager {
public:
    explicit FileManager(const std::string& filePath);

    bool loadCustomers(std::vector<Customer>& customers, int& nextAccountNumber) const;
    bool saveCustomers(const std::vector<Customer>& customers,
                       int nextAccountNumber) const;

    const std::string& getFilePath() const;

private:
    std::string filePath_;
};

#endif
