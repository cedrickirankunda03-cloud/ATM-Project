#ifndef ACCOUNT_H
#define ACCOUNT_H

#include <string>

enum class AccountType {
    Savings,
    Current
};

class Account {
private:
    std::string accountNumber;
    std::string ownerName;
    std::string pin;
    double balance;
    AccountType type;

public:
    Account(const std::string& accountNumber,
        const std::string& ownerName,
        const std::string& pin,
        double initialBalance,
        AccountType type);

    std::string getAccountNumber() const;
    std::string getOwnerName() const;
    double getBalance() const;
    AccountType getType() const;

    bool verifyPin(const std::string& enteredPin) const;
    bool changePIN(const std::string& oldPin, const std::string& newPin);

    bool deposit(double amount);
    bool withdraw(double amount);
};

#endif