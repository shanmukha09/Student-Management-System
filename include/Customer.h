#ifndef CUSTOMER_H
#define CUSTOMER_H

#include <string>

class Customer {
public:
    Customer();
    Customer(int accountNumber, const std::string& name, double balance,
             const std::string& pinHash);

    int getAccountNumber() const;
    const std::string& getName() const;
    double getBalance() const;
    const std::string& getPinHash() const;

    void setName(const std::string& name);
    void setPinHash(const std::string& pinHash);

    bool deposit(double amount);
    bool withdraw(double amount);

    std::string serialize() const;
    static Customer deserialize(const std::string& line);

private:
    int accountNumber_;
    std::string name_;
    double balance_;
    std::string pinHash_;
};

#endif
