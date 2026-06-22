#ifndef BANK_H
#define BANK_H

#include <string>
#include <vector>

#include "Customer.h"
#include "FileManager.h"

class Bank {
public:
    explicit Bank(const std::string& dataFilePath);

    bool createAccount(const std::string& name, const std::string& pin,
                       double initialDeposit);
    bool deposit(int accountNumber, const std::string& pin, double amount);
    bool withdraw(int accountNumber, const std::string& pin, double amount);
    bool checkBalance(int accountNumber, const std::string& pin,
                      double& balanceOut) const;
    bool changePin(int accountNumber, const std::string& currentPin,
                   const std::string& newPin);

    void displayAllAccounts() const;
    bool accountExists(int accountNumber) const;

private:
    std::vector<Customer> customers_;
    FileManager fileManager_;
    int nextAccountNumber_;

    Customer* findCustomer(int accountNumber);
    const Customer* findCustomer(int accountNumber) const;
    bool authenticate(int accountNumber, const std::string& pin) const;
    bool persist();
};

#endif
