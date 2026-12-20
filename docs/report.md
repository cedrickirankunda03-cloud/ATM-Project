# PPOIS Final Project Report: Multi-Account ATM System

**GitHub Repository Link:** https://github.com/cedrickirankunda03-cloud/ATM-Project

## 1. General Description
This project is a fully functional, simulated Automated Teller Machine (ATM) system built in C++. Unlike a basic single-user banking app, this project simulates a physical ATM machine that can handle multiple different customers. Users can insert different "cards" (account numbers), enter their secure PINs, and perform transactions on their specific accounts. The system features text-to-speech voice guidance, multi-language support, and a robust security layer.

## 2. Architecture
The project follows a strict separation of concerns (MVC-inspired) to ensure clean, maintainable code:
* **The Bank Core (Data & Logic):** Handled by the `Bank`, `Account`, and `Transaction` classes. This layer only handles math, STL data storage, and business rules.
* **The ATM Interface (UI & Security):** Handled by the `ATM`, `Validator`, and `VoiceGuidance` classes. This layer handles the menus, text-to-speech, safe input handling, and PIN authentication.
* **Continuous Integration:** A GitHub Actions pipeline automatically builds the project and runs unit tests on a Linux environment.

## 3. Entities
The system utilizes the following main entities:
* **Account:** Represents a single customer's bank account.
* **Bank:** The database holding all accounts.
* **Transaction:** Represents a financial movement (Deposit, Withdraw, Transfer).
* **ATM:** The physical machine interface that users interact with.

## 4. Classes
The system is built using Object-Oriented Programming (OOP) and C++ Templates:
* **Bank:** The central database that holds all accounts in a `std::map`.
* **Account:** Stores the account number, owner name, PIN, balance, and account type.
* **Transaction (Abstract Base Class):** Demonstrates Polymorphism. `Deposit`, `Withdraw`, and `Transfer` inherit from this base class.
* **ATM:** The physical machine interface. Connects to the Bank and manages the current session.
* **VoiceGuidance (Abstract Base Class):** `EnglishVoice` and `FrenchVoice` inherit from this for multi-language text-to-speech.
* **Validator:** A static utility class that prevents crashes on invalid input.
* **Repository<T>:** A C++ Template class demonstrating generic programming for data storage.

## 5. Key Functionality
* **Multi-Account Support (FR24):** The ATM loop waits for a user to insert a card. Different users have different balances and PINs.
* **PIN Authentication & Lockout (FR2, FR21):** Users must enter a 4-digit PIN. Three failed attempts block the session.
* **Transactions (FR4, FR5):** Safe deposits and withdrawals with validation.
* **Change PIN (FR10):** Authenticated users can securely change their PIN.
* **Spoken Voice Guidance (FR16, FR26):** The ATM talks to the user using the operating system's text-to-speech engine.
* **Daily Limit & ATM Cash (FR22, FR23):** Withdrawals are blocked if they exceed the $1000 daily limit or the ATM's $5000 cash limit.
* **Mini Statement & History (FR13, FR14):** Users can view their last 5 transactions.

## 6. Key Points from Code
**1. Polymorphism (Voice Guidance):**
```cpp
std::unique_ptr<VoiceGuidance> voice = std::make_unique<EnglishVoice>();
voice->speakWelcome();
voice = std::make_unique<FrenchVoice>();
2. Template Class (Repository.h):

cpp
template <typename T>
class Repository {
    std::map<std::string, T> database;
    // ... save and retrieve functions
};
3. Safe Input (Validator):

cpp
// If user types "ABC", the program loops safely without crashing
int choice = Validator::getValidInt("Enter choice: ", 1, 8);
7. Example of Tests
We use Google Test for unit testing. Here is an example of testing a Bank Transfer:

cpp
TEST(BankTest, BankTransfer) {
    Bank bank;
    bank.addAccount(Account("1001", "Cedrick", "1234", 1000.0, AccountType::Savings));
    bank.addAccount(Account("1002", "Nathan", "5678", 500.0, AccountType::Current));

    EXPECT_TRUE(bank.transfer("1001", "1002", 200.0));
    EXPECT_EQ(bank.findAccount("1001")->getBalance(), 800.0);
    EXPECT_EQ(bank.findAccount("1002")->getBalance(), 700.0);
}
8. Example of Project Tracker
Our team used a GitHub Projects Kanban board to track progress from "Todo" to "Done." The board contains columns for Planned, In Progress, Under Review, and Completed. All tasks were completed and moved to the "Done" column.

9. Overall Structure & Project Demo
The project is organized into a clean directory structure:

include/ (Header files)

src/ (Source files)

tests/ (Google Test files)

docs/ (Documentation)

The ATM can be run by building the project with CMake and executing the ATM_Project binary. It prompts the user to insert a card, authenticates via PIN, and provides a full menu of banking operations.

10. Conclusion
Summary: We successfully built a robust, multi-account C++ ATM application. By dividing the work by architecture (UI vs. Data) and using branches/Pull Requests, we managed a complex codebase, resolved merge conflicts, and achieved a 100% green CI pipeline with passing unit tests.
