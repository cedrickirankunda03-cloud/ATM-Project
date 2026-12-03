#include "VoiceGuidance.h"
#include <iostream>
#include <string>

// Helper function to make the computer actually speak
void speakOutLoud(const std::string& text) {
    // Print to screen first (so you can read it)
    std::cout << "[Voice]: " << text << "\n";
    
    // Use Windows PowerShell to speak the text
    std::string command = "powershell -c \"Add-Type -AssemblyName System.Speech; (New-Object System.Speech.Synthesis.SpeechSynthesizer).Speak('" + text + "')\"";
    system(command.c_str());
}

// ==========================================
// ENGLISH VOICE
// ==========================================
void EnglishVoice::speakWelcome() const {
    speakOutLoud("Welcome to the ATM.");
}

void EnglishVoice::speakPinPrompt() const {
    speakOutLoud("Please enter your 4-digit PIN.");
}

void EnglishVoice::speakBalance(double balance) const {
    speakOutLoud("Your current balance is " + std::to_string((int)balance) + " dollars.");
}

void EnglishVoice::speakWithdrawSuccess(double amount) const {
    speakOutLoud("Please take your cash: " + std::to_string((int)amount) + " dollars.");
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
    speakOutLoud("Votre solde est de " + std::to_string((int)balance) + " dollars.");
}

void FrenchVoice::speakWithdrawSuccess(double amount) const {
    speakOutLoud("Prenez vos especes: " + std::to_string((int)amount) + " dollars.");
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