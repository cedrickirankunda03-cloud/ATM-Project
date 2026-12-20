
#include "VoiceGuidance.h"

#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

namespace {

std::string formatAmount(double amount) {
    std::ostringstream stream;
    stream << std::fixed << std::setprecision(2) << amount;
    return stream.str();
}

void speakOutLoud(const std::string& message) {
    std::cout << "[Voice]: " << message << '\n';

#ifdef _WIN32
    // Escape apostrophes for a PowerShell single-quoted string.
    std::string safe = message;

    for (std::size_t i = 0; i < safe.size(); ++i) {
        if (safe[i] == '\'') {
            safe.insert(i, 1, '\'');
            ++i;
        }
    }

    std::string command =
        "powershell.exe -NoProfile -NonInteractive -Command "
        "\"Add-Type -AssemblyName System.Speech; "
        "$speaker = New-Object System.Speech.Synthesis.SpeechSynthesizer; "
        "$speaker.Speak('" + safe + "'); "
        "$speaker.Dispose()\"";

    std::system(command.c_str());
#endif
}

}

// ==========================================
// ENGLISH VOICE
// ==========================================

void EnglishVoice::speakWelcome() const {
    speakOutLoud("Welcome to the ATM.");
}

void EnglishVoice::speakPinPrompt() const {
    speakOutLoud("Please enter your 4 digit PIN.");
}

void EnglishVoice::speakBalance(double balance) const {
    speakOutLoud(
        "Your current balance is " +
        formatAmount(balance) + " dollars."
    );
}

void EnglishVoice::speakWithdrawSuccess(double amount) const {
    speakOutLoud(
        "Please take your cash: " +
        formatAmount(amount) + " dollars."
    );
}

void EnglishVoice::speakWithdrawFail() const {
    speakOutLoud("Transaction failed. Insufficient funds.");
}

void EnglishVoice::speakCardRemoval() const {
    speakOutLoud("Please remember to take your bank card.");
}

void EnglishVoice::speakGoodbye() const {
    speakOutLoud("Thank you for using our ATM. Goodbye.");
}

// ==========================================
// FRENCH VOICE
// ==========================================

void FrenchVoice::speakWelcome() const {
    speakOutLoud("Bienvenue a l'ATM.");
}

void FrenchVoice::speakPinPrompt() const {
    speakOutLoud("Veuillez entrer votre code PIN.");
}

void FrenchVoice::speakBalance(double balance) const {
    speakOutLoud(
        "Votre solde est de " +
        formatAmount(balance) + " dollars."
    );
}

void FrenchVoice::speakWithdrawSuccess(double amount) const {
    speakOutLoud(
        "Veuillez prendre votre argent : " +
        formatAmount(amount) + " dollars."
    );
}

void FrenchVoice::speakWithdrawFail() const {
    speakOutLoud("Echec de la transaction. Fonds insuffisants.");
}

void FrenchVoice::speakCardRemoval() const {
    speakOutLoud("N'oubliez pas de prendre votre carte bancaire.");
}

void FrenchVoice::speakGoodbye() const {
    speakOutLoud("Merci d'avoir utilise notre ATM. Au revoir.");
}
