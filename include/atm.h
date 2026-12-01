#ifndef ATM_H
#define ATM_H

#include <string>
#include <memory>
#include "VoiceGuidance.h"
#include "Validator.h"
#include "Bank.h"

class ATM {
private:
    Bank& bank;           
    std::string currentCard; 
    std::unique_ptr<VoiceGuidance> voice;
    int failedPinAttempts = 0;
    
    // Requirements Tracking
    double withdrawnToday = 0.0;
    double dailyLimit = 1000.0;
    double atmCash = 5000.0;

    void handleDeposit();
    void handleWithdraw();
    void handleLanguageChange();
    void handleTransfer();
    void handleChangePIN();

public:
    ATM(Bank& bankRef); 
    void insertCard(const std::string& cardNumber);
    void start(); 
};

#endif