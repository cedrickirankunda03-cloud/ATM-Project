# PPOIS Final Project Report: Multi-Account ATM System

**GitHub Repository Link:** [https://github.com/cedrickirankunda03-cloud/ATM-Project](https://github.com/cedrickirankunda03-cloud/ATM-Project)

## 1. General Description
This project is a fully functional, simulated Automated Teller Machine (ATM) system built in C++. Unlike a basic single-user banking app, this project simulates a physical ATM machine that can handle multiple different customers. Users can insert different "cards" (account numbers), enter their secure PINs, and perform transactions on their specific accounts. The system features text-to-speech voice guidance, multi-language support, and a robust security layer.

## 2. Architecture
The project follows a strict separation of concerns (MVC-inspired) to ensure clean, maintainable code:
*   **The Bank Core (Data & Logic):** Handled by the `Bank`, `Account`, and `Transaction` classes. This layer knows nothing about the user interface; it only handles math, STL data storage, and business rules.
*   **The ATM Interface (UI & Security):** Handled by the `ATM`, `Validator`, and `VoiceGuidance` classes. This layer handles the menus, text-to-speech, safe input handling, and PIN authentication.
*   **Continuous Integration:** A GitHub Actions pipeline automatically builds the project and runs unit tests on a Linux environment to ensure code quality.

## 3. Entities
The system utilizes the following main entities:
*   **Account:** Represents a single customer's bank account.
*   **Bank:** The database holding all accounts.
*   **Transaction:** Represents a financial movement (Deposit, Withdraw, Transfer).
*   **ATM:** The physical machine interface that users interact with.

## 4. Classes
The system is built using Object-Oriented Programming (OOP) and C++ Templates:
*   **`Bank`**: The central database that holds all accounts in a `std::map`. It manages transactions between accounts.
*   **`Account`**: Stores the account number, owner name, PIN, balance, and account type.
*   **`Transaction` (Abstract Base Class)**: Demonstrates Polymorphism. `Deposit`, `Withdraw`, and `Transfer` inherit from this base class to execute specific money movements.
*   **`ATM`**: The physical machine interface. It connects to the `Bank` and manages the current user session.
*   **`VoiceGuidance` (Abstract Base Class)**: `EnglishVoice` and `FrenchVoice` inherit from this to provide multi-language text-to-speech.
*   **`Validator`**: A static utility class that prevents the program from crashing when a user types invalid input.
*   **`Repository<T>`**: A C++ Template class demonstrating generic programming for data storage.

## 5. Key Functionality
*   **Multi-Account Support (FR24):** The ATM loop waits for a user to insert a card. Different users have different balances and PINs.
*   **PIN Authentication & Lockout (FR2, FR21):** Users must enter a 4-digit PIN. Three failed attempts block the session.
*   **Transactions (FR4, FR5):** Safe deposits and withdrawals with validation.
*   **Change PIN (FR10):** Authenticated users can securely change their PIN.
*   **Spoken Voice Guidance (FR16, FR26):** The ATM talks to the user using the operating system's text-to-speech engine.
*   **Daily Limit & ATM Cash (FR22, FR23):** Withdrawals are blocked if they exceed the $1000 daily limit or the ATM's $5000 cash limit.
*   **Mini Statement & History (FR13, FR14):** Users can view their last 5 transactions.

## 6. Key Points from Code
**Polymorphism (Voice Guidance):**
```cpp
std::unique_ptr<VoiceGuidance> voice = std::make_unique<EnglishVoice>();
voice->speakWelcome();
// If the user changes language, we swap the pointer dynamically:
voice = std::make_unique<FrenchVoice>();
