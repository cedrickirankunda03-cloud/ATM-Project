#include "Account.h"

Account::Account(const std::string& accountNumber,
    const std::string& ownerName,
    const std::string& pin,
    double initialBalance,
    AccountType type)
    : accountNumber(accountNumber),
    ownerName(ownerName),
    pin(pin),
    balance(initialBalance >= 0 ? initialBalance : 0.0),
    type(type)
{
}

std::string Account::getAccountNumber() const { return accountNumber; }
std::string Account::getOwnerName() const { return ownerName; }
double Account::getBalance() const { return balance; }
AccountType Account::getType() const { return type; }

bool Account::verifyPin(const std::string& enteredPin) const {
    return enteredPin == pin;
}

bool Account::changePIN(const std::string& oldPin, const std::string& newPin) {
    if (oldPin != pin) return false;
    if (newPin.length() != 4) return false;
    pin = newPin;
    return true;
}

bool Account::deposit(double amount) {
    if (amount <= 0) return false;
    balance += amount;
    return true;
}

bool Account::withdraw(double amount) {
    if (amount <= 0 || amount > balance) return false;
    balance -= amount;
    return true;
}