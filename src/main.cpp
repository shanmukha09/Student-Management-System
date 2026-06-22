#include "Bank.h"

#include <iostream>
#include <iomanip>
#include <limits>
#include <string>

namespace {
void clearInputBuffer() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

int readInt(const std::string& prompt) {
    int value = 0;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value) {
            clearInputBuffer();
            return value;
        }

        std::cout << "Invalid input. Please enter a whole number.\n";
        clearInputBuffer();
    }
}

double readAmount(const std::string& prompt) {
    double value = 0.0;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value) {
            clearInputBuffer();
            return value;
        }

        std::cout << "Invalid input. Please enter a numeric amount.\n";
        clearInputBuffer();
    }
}

std::string readLine(const std::string& prompt) {
    std::string value;
    std::cout << prompt;
    std::getline(std::cin, value);
    return value;
}

std::string readPin(const std::string& prompt) {
    std::string pin;
    std::cout << prompt;
    std::getline(std::cin, pin);
    return pin;
}

void printHeader() {
    std::cout << "\n=======================================\n";
    std::cout << "     BANK MANAGEMENT APPLICATION\n";
    std::cout << "=======================================\n";
}

void printMenu() {
    std::cout << "\n1. Create New Account\n";
    std::cout << "2. Deposit Money\n";
    std::cout << "3. Withdraw Money\n";
    std::cout << "4. Check Balance\n";
    std::cout << "5. Change PIN\n";
    std::cout << "6. View All Accounts\n";
    std::cout << "0. Exit\n";
}
}  // namespace

int main() {
    Bank bank("data/customers.dat");
    int choice = -1;

    while (choice != 0) {
        printHeader();
        printMenu();
        choice = readInt("Enter your choice: ");

        switch (choice) {
            case 1: {
                const std::string name = readLine("Enter account holder name: ");
                const std::string pin = readPin("Set a 4 to 6 digit PIN: ");
                const double initialDeposit =
                    readAmount("Enter initial deposit amount: ");
                bank.createAccount(name, pin, initialDeposit);
                break;
            }
            case 2: {
                const int accountNumber = readInt("Enter account number: ");
                const std::string pin = readPin("Enter PIN: ");
                const double amount = readAmount("Enter deposit amount: ");
                bank.deposit(accountNumber, pin, amount);
                break;
            }
            case 3: {
                const int accountNumber = readInt("Enter account number: ");
                const std::string pin = readPin("Enter PIN: ");
                const double amount = readAmount("Enter withdrawal amount: ");
                bank.withdraw(accountNumber, pin, amount);
                break;
            }
            case 4: {
                const int accountNumber = readInt("Enter account number: ");
                const std::string pin = readPin("Enter PIN: ");
                double balance = 0.0;
                if (bank.checkBalance(accountNumber, pin, balance)) {
                    std::cout << "Current Balance: $" << std::fixed
                              << std::setprecision(2) << balance << '\n';
                }
                break;
            }
            case 5: {
                const int accountNumber = readInt("Enter account number: ");
                const std::string currentPin = readPin("Enter current PIN: ");
                const std::string newPin = readPin("Enter new PIN: ");
                bank.changePin(accountNumber, currentPin, newPin);
                break;
            }
            case 6:
                bank.displayAllAccounts();
                break;
            case 0:
                std::cout << "Thank you for using the Bank Management Application.\n";
                break;
            default:
                std::cout << "Invalid choice. Please try again.\n";
                break;
        }

        if (choice != 0) {
            std::cout << "\nPress Enter to continue...";
            std::cin.get();
        }
    }

    return 0;
}
