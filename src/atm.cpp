#include "atm.h"
#include <iostream>
#include <iomanip>

ATM::ATM(Bank& bankRef) : bank(bankRef) {
    voice = std::make_unique<EnglishVoice>();
}

void ATM::insertCard(const std::string& cardNumber) {
    currentCard = cardNumber;
    failedPinAttempts = 0;
}

void ATM::start() {
    voice->speakWelcome();
    
    Account* account = bank.findAccount(currentCard);
    if (account == nullptr) {
        std::cout << "[Error]: Card not recognized by the bank.\n";
        return;
    }

    // FR2 & FR21: PIN Verification & Limit
    bool authenticated = false;
    while (failedPinAttempts < 3) {
        std::cout << "\nEnter your 4-digit PIN: ";
        std::string enteredPin;
        std::cin >> enteredPin;

        if (account->verifyPin(enteredPin)) { 
            authenticated = true;
            std::cout << "Authentication successful!\n";
            break; 
        } else {
            failedPinAttempts++;
            std::cout << "Incorrect PIN. Attempts remaining: " << (3 - failedPinAttempts) << "\n";
        }
    }

    if (!authenticated) {
        std::cout << "\n[System]: Account temporarily blocked.\n";
        return; 
    }

    bool sessionActive = true;
    while (sessionActive) {
        std::cout << "\n==============================\n";
        std::cout << "          ATM MENU            \n";
        std::cout << "==============================\n";
        std::cout << "1. Check Balance\n";
        std::cout << "2. Deposit\n";
        std::cout << "3. Withdraw\n";
        std::cout << "4. Transfer Money\n";
        std::cout << "5. Mini Statement\n";
        std::cout << "6. Change PIN\n";
        std::cout << "7. Change Language\n";
        std::cout << "8. Exit\n";

        int choice = Validator::getValidInt("Enter choice: ", 1, 8);

        if (choice == 1) {
            voice->speakBalance(account->getBalance());
            std::cout << "Current Balance: $" << account->getBalance() << "\n";
        } 
        else if (choice == 2) { handleDeposit(); } 
        else if (choice == 3) { handleWithdraw(); } 
        else if (choice == 4) { handleTransfer(); }
        else if (choice == 5) {
            std::cout << "\n--- Mini Statement (Last 5) ---\n";
            for (const auto& t : bank.getMiniStatement()) std::cout << t << "\n";
        }
        else if (choice == 6) { handleChangePIN(); }
        else if (choice == 7) { handleLanguageChange(); }
        else if (choice == 8) { sessionActive = false; }
    }

    // FR17: Card Removal Reminder
    voice->speakCardRemoval(); // <--- ADDED THIS LINE
    std::cout << "\n[System]: Please take your bank card.\n";
    Validator::getValidInt("Press 1 to confirm you have taken your card: ", 1, 1);
    voice->speakGoodbye();
}

void ATM::handleDeposit() {
    double amount = Validator::getValidAmount("Enter deposit amount: $");
    if (bank.deposit(currentCard, amount)) {
        std::cout << "Success! Deposited $" << amount << "\n";
        
        // FR15: Transaction Receipt
        std::cout << "\n================ RECEIPT ================\n";
        std::cout << "Operation: Deposit\n";
        std::cout << "Amount: $" << std::fixed << std::setprecision(2) << amount << "\n";
        std::cout << "New Balance: $" << bank.findAccount(currentCard)->getBalance() << "\n";
        std::cout << "=========================================\n";
        
    } else {
        std::cout << "Error: Invalid amount.\n";
    }
}

void ATM::handleWithdraw() {
    double amount = Validator::getValidAmount("Enter withdraw amount: $");
    
    // FR22: Daily Limit Check
    if (withdrawnToday + amount > dailyLimit) {
        std::cout << "[Error]: Daily withdrawal limit of $" << dailyLimit << " exceeded.\n";
        return;
    }
    
    // FR23: ATM Cash Check
    if (amount > atmCash) {
        std::cout << "[Error]: ATM does not have enough cash.\n";
        return;
    }

    if (bank.withdraw(currentCard, amount)) {
        withdrawnToday += amount;
        atmCash -= amount;
        voice->speakWithdrawSuccess(amount);
        
        // FR15: Transaction Receipt
        std::cout << "\n================ RECEIPT ================\n";
        std::cout << "Operation: Withdrawal\n";
        std::cout << "Amount: $" << std::fixed << std::setprecision(2) << amount << "\n";
        std::cout << "New Balance: $" << bank.findAccount(currentCard)->getBalance() << "\n";
        std::cout << "=========================================\n";
        
    } else {
        voice->speakWithdrawFail();
    }
}

void ATM::handleTransfer() {
    std::cout << "Enter recipient account number: ";
    std::string recipient; std::cin >> recipient;
    double amount = Validator::getValidAmount("Enter transfer amount: $");
    
    if (bank.transfer(currentCard, recipient, amount)) {
        std::cout << "Transfer successful!\n";
    } else {
        std::cout << "Transfer failed. Check recipient number and balance.\n";
    }
}

void ATM::handleChangePIN() {
    std::cout << "\n--- Change PIN ---\n";
    std::cout << "Enter current PIN: ";
    std::string oldPin; std::cin >> oldPin;
    std::cout << "Enter new 4-digit PIN: ";
    std::string newPin; std::cin >> newPin;

    Account* account = bank.findAccount(currentCard);
    if (account && account->changePIN(oldPin, newPin)) {
        std::cout << "Success! Your PIN has been changed.\n";
    } else {
        std::cout << "Error: Invalid current PIN, or new PIN is not 4 digits.\n";
    }
}

void ATM::handleLanguageChange() {
    std::cout << "1. English\n2. French\n";
    int lang = Validator::getValidInt("Select language: ", 1, 2);
    if (lang == 1) voice = std::make_unique<EnglishVoice>();
    else voice = std::make_unique<FrenchVoice>();
    voice->speakWelcome();
}