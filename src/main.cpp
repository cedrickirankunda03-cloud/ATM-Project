#include "Bank.h"
#include "atm.h"
#include <iostream>

int main() {
    Bank bank;
    
    // FR24: Multiple Account Support (Savings and Current)
    bank.addAccount(Account("1001", "Cedrick", "1234", 5000.0, AccountType::Savings));
    bank.addAccount(Account("1002", "Nathan", "5678", 1500.0, AccountType::Current));

    ATM atmMachine(bank);

    std::cout << "====================================\n";
    std::cout << "     WELCOME TO THE ATM MACHINE     \n";
    std::cout << "====================================\n";

    while (true) {
        std::cout << "\n[ATM]: Insert Card (1001, 1002) or '0' to quit: ";
        std::string card;
        std::cin >> card;

        if (card == "0") break;

        atmMachine.insertCard(card);
        atmMachine.start();
    }

    std::cout << "[ATM]: Shutting down.\n";
    return 0;
}