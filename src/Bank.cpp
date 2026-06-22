#include "Bank.h"

#include "SecurityUtils.h"

#include <iostream>
#include <iomanip>

Bank::Bank(const std::string& dataFilePath)
    : customers_(), fileManager_(dataFilePath), nextAccountNumber_(1001) {
    if (!fileManager_.loadCustomers(customers_, nextAccountNumber_)) {
        std::cerr << "Warning: Could not load customer data. Starting with an empty bank.\n";
        customers_.clear();
        nextAccountNumber_ = 1001;
    }
}

bool Bank::createAccount(const std::string& name, const std::string& pin,
                         double initialDeposit) {
    if (name.empty()) {
        std::cerr << "Account holder name cannot be empty.\n";
        return false;
    }

    if (!SecurityUtils::isValidPin(pin)) {
        std::cerr << "PIN must be 4 to 6 digits.\n";
        return false;
    }

    if (initialDeposit < 0.0) {
        std::cerr << "Initial deposit cannot be negative.\n";
        return false;
    }

    const int accountNumber = nextAccountNumber_++;
    customers_.emplace_back(accountNumber, name, initialDeposit,
                            SecurityUtils::hashPin(pin));

    if (!persist()) {
        customers_.pop_back();
        --nextAccountNumber_;
        std::cerr << "Failed to save account data.\n";
        return false;
    }

    std::cout << "Account created successfully.\n";
    std::cout << "Account Number: " << accountNumber << '\n';
    std::cout << "Account Holder: " << name << '\n';
    std::cout << "Opening Balance: $" << std::fixed << std::setprecision(2)
              << initialDeposit << '\n';
    return true;
}

bool Bank::deposit(int accountNumber, const std::string& pin, double amount) {
    if (!authenticate(accountNumber, pin)) {
        return false;
    }

    Customer* customer = findCustomer(accountNumber);
    if (customer == nullptr) {
        std::cerr << "Account not found.\n";
        return false;
    }

    if (!customer->deposit(amount)) {
        std::cerr << "Deposit amount must be greater than zero.\n";
        return false;
    }

    if (!persist()) {
        customer->withdraw(amount);
        std::cerr << "Failed to save updated balance.\n";
        return false;
    }

    std::cout << "Deposit successful.\n";
    std::cout << "New Balance: $" << std::fixed << std::setprecision(2)
              << customer->getBalance() << '\n';
    return true;
}

bool Bank::withdraw(int accountNumber, const std::string& pin, double amount) {
    if (!authenticate(accountNumber, pin)) {
        return false;
    }

    Customer* customer = findCustomer(accountNumber);
    if (customer == nullptr) {
        std::cerr << "Account not found.\n";
        return false;
    }

    if (!customer->withdraw(amount)) {
        std::cerr << "Invalid withdrawal. Check amount and available balance.\n";
        return false;
    }

    if (!persist()) {
        customer->deposit(amount);
        std::cerr << "Failed to save updated balance.\n";
        return false;
    }

    std::cout << "Withdrawal successful.\n";
    std::cout << "New Balance: $" << std::fixed << std::setprecision(2)
              << customer->getBalance() << '\n';
    return true;
}

bool Bank::checkBalance(int accountNumber, const std::string& pin,
                        double& balanceOut) const {
    if (!authenticate(accountNumber, pin)) {
        return false;
    }

    const Customer* customer = findCustomer(accountNumber);
    if (customer == nullptr) {
        std::cerr << "Account not found.\n";
        return false;
    }

    balanceOut = customer->getBalance();
    return true;
}

bool Bank::changePin(int accountNumber, const std::string& currentPin,
                     const std::string& newPin) {
    if (!authenticate(accountNumber, currentPin)) {
        return false;
    }

    if (!SecurityUtils::isValidPin(newPin)) {
        std::cerr << "New PIN must be 4 to 6 digits.\n";
        return false;
    }

    Customer* customer = findCustomer(accountNumber);
    if (customer == nullptr) {
        std::cerr << "Account not found.\n";
        return false;
    }

    const std::string previousHash = customer->getPinHash();
    customer->setPinHash(SecurityUtils::hashPin(newPin));

    if (!persist()) {
        customer->setPinHash(previousHash);
        std::cerr << "Failed to save updated PIN.\n";
        return false;
    }

    std::cout << "PIN updated successfully.\n";
    return true;
}

void Bank::displayAllAccounts() const {
    if (customers_.empty()) {
        std::cout << "No customer accounts found.\n";
        return;
    }

    std::cout << "\n--- Customer Accounts ---\n";
    for (const Customer& customer : customers_) {
        std::cout << "Account: " << customer.getAccountNumber()
                  << " | Name: " << customer.getName()
                  << " | Balance: $" << std::fixed << std::setprecision(2)
                  << customer.getBalance() << '\n';
    }
    std::cout << "-------------------------\n";
}

bool Bank::accountExists(int accountNumber) const {
    return findCustomer(accountNumber) != nullptr;
}

Customer* Bank::findCustomer(int accountNumber) {
    for (Customer& customer : customers_) {
        if (customer.getAccountNumber() == accountNumber) {
            return &customer;
        }
    }
    return nullptr;
}

const Customer* Bank::findCustomer(int accountNumber) const {
    for (const Customer& customer : customers_) {
        if (customer.getAccountNumber() == accountNumber) {
            return &customer;
        }
    }
    return nullptr;
}

bool Bank::authenticate(int accountNumber, const std::string& pin) const {
    const Customer* customer = findCustomer(accountNumber);
    if (customer == nullptr) {
        std::cerr << "Account not found.\n";
        return false;
    }

    if (!SecurityUtils::verifyPin(pin, customer->getPinHash())) {
        std::cerr << "Authentication failed. Invalid PIN.\n";
        return false;
    }

    return true;
}

bool Bank::persist() {
    return fileManager_.saveCustomers(customers_, nextAccountNumber_);
}
