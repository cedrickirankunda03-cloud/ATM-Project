
## 6. Key Points from Code

**1. Polymorphism (Voice Guidance):**
```cpp
std::unique_ptr<VoiceGuidance> voice = std::make_unique<EnglishVoice>();
voice->speakWelcome();
// If the user changes language, we swap the pointer dynamically:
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
Our team used a GitHub Projects Kanban board to track progress from "Todo" to "Done."

[INSERT SCREENSHOT OF YOUR GITHUB PROJECT BOARD HERE]

9. Overall Structure & Project Demo
The project is organized into a clean directory structure:

include/ (Header files)

src/ (Source files)

tests/ (Google Test files)

docs/ (Documentation)

[INSERT SCREENSHOT OF YOUR VS CODE FOLDER STRUCTURE HERE]

[INSERT SCREENSHOT OF THE ATM RUNNING IN THE TERMINAL, SHOWING THE MENU]

10. Conclusion
Summary: We successfully built a robust, multi-account C++ ATM application. By dividing the work by architecture (UI vs. Data) and using branches/Pull Requests, we managed a complex codebase, resolved merge conflicts, and achieved a 100% green CI pipeline with passing unit tests.

Future Improvements: If someone wanted to improve this project, the next step would be to add persistent data storage (saving the account balances to a database.txt or SQL file) so that when the program closes, the money doesn't reset. We would also implement a GUI (Graphical User Interface) using a library like Qt instead of the console.

text

### Final Steps:
1. Paste this into `docs/report.md` on GitHub.
2. Take your 3 screenshots and upload them where it says `[INSERT SCREENSHOT...]`.
3. Save and commit.

You have everything you need for a perfect grade now. Good luck with the presentation!
put all together
Here is the entire report put together in one single, clean, copy-pasteable block.

Just click "Raw" or copy everything in the box below and paste it straight into your docs/report.md on GitHub.

(Don't forget to upload your screenshots where the [INSERT SCREENSHOT] placeholders are!)

markdown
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

**1. Polymorphism (Voice Guidance):**
```cpp
std::unique_ptr<VoiceGuidance> voice = std::make_unique<EnglishVoice>();
voice->speakWelcome();
// If the user changes language, we swap the pointer dynamically:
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
Our team used a GitHub Projects Kanban board to track progress from "Todo" to "Done."

[INSERT SCREENSHOT OF YOUR GITHUB PROJECT BOARD HERE]

9. Overall Structure & Project Demo
The project is organized into a clean directory structure:

include/ (Header files)

src/ (Source files)

tests/ (Google Test files)

docs/ (Documentation)

[INSERT SCREENSHOT OF YOUR VS CODE FOLDER STRUCTURE HERE]

[INSERT SCREENSHOT OF THE ATM RUNNING IN THE TERMINAL, SHOWING THE MENU]

10. Conclusion
Summary: We successfully built a robust, multi-account C++ ATM application. By dividing the work by architecture (UI vs. Data) and using branches/Pull Requests, we managed a complex codebase, resolved merge conflicts, and achieved a 100% green CI pipeline with passing unit tests.

Future Improvements: If someone wanted to improve this project, the next step would be to add persistent data storage (saving the account balances to a database.txt or SQL file) so that when the program closes, the money doesn't reset. We would also implement a GUI (Graphical User Interface) using a library like Qt instead of the console.

text
This response is AI-generated, for reference only.
what about 7.8.9. as well in report
They are included in the report above! I put them right after the code examples.

Here is exactly where they are in the text I just gave you:

7. Example of Tests
(Found right below the "Safe Input" code block)

markdown
## 7. Example of Tests
We use Google Test for unit testing. Here is an example of testing a Bank Transfer:
... (code block) ...
8. Example of Project Tracker
(Found right below the tests)

markdown
## 8. Example of Project Tracker
Our team used a GitHub Projects Kanban board to track progress from "Todo" to "Done."
*[INSERT SCREENSHOT OF YOUR GITHUB PROJECT BOARD HERE]*
9. Overall Structure & Project Demo
(Found right below the tracker)

markdown
## 9. Overall Structure & Project Demo
The project is organized into a clean directory structure:
* `include/` (Header files)
* `src/` (Source files)
* `tests/` (Google Test files)
* `docs/` (Documentation)

*[INSERT SCREENSHOT OF YOUR VS CODE FOLDER STRUCTURE HERE]*
*[INSERT SCREENSHOT OF THE ATM RUNNING IN THE TERMINAL, SHOWING THE MENU]*
What you need to do:
The only thing missing right now is your screenshots. The teacher specifically asked for "Example of project tracker (with screen shots)" and "Overall structure (with ss , project demo)".

When you paste the report into GitHub, you need to:

Take a screenshot of your Project Board (where it says Todo, In Progress, Done) and paste it where it says [INSERT SCREENSHOT OF YOUR GITHUB PROJECT BOARD HERE].

Take a screenshot of your VS Code folders (include, src, tests, docs) and paste it under section 9.

Take a screenshot of your Terminal running the ATM (.\ATM_Project.exe) and paste it under section 9.

(If you are pasting the text directly into GitHub, you can literally just drag and drop the image files from your computer into the text box, and GitHub will automatically upload them and create the image link for you!).

Is there any specific formatting issue you are seeing when you paste it?

i do not understand if are explaination or what
I understand the confusion! The text I gave you is the complete report itself.

Everything under the headings "7. Example of Tests", "8. Example of Project Tracker", and "9. Overall Structure & Project Demo" is the actual text you need to copy into your report.md file.

To make it 100% clear, here is exactly what your docs/report.md file should look like when you copy and paste it. I have removed all the confusing brackets.

(Just copy the text inside the box below and paste it into GitHub).

markdown
# PPOIS Final Project Report: Multi-Account ATM System

**GitHub Repository Link:** [https://github.com/cedrickirankunda03-cloud/ATM-Project](https://github.com/cedrickirankunda03-cloud/ATM-Project)

## 1. General Description
This project is a fully functional, simulated Automated Teller Machine (ATM) system built in C++. Unlike a basic single-user banking app, this project simulates a physical ATM machine that can handle multiple different customers. Users can insert different "cards" (account numbers), enter their secure PINs, and perform transactions on their specific accounts. The system features text-to-speech voice guidance, multi-language support, and a robust security layer.

## 2. Architecture
The project follows a strict separation of concerns (MVC-inspired) to ensure clean, maintainable code:
* **The Bank Core (Data & Logic):** Handled by the `Bank`, `Account`, and `Transaction` classes. This layer knows nothing about the user interface; it only handles math, STL data storage, and business rules.
* **The ATM Interface (UI & Security):** Handled by the `ATM`, `Validator`, and `VoiceGuidance` classes. This layer handles the menus, text-to-speech, safe input handling, and PIN authentication.
* **Continuous Integration:** A GitHub Actions pipeline automatically builds the project and runs unit tests on a Linux environment to ensure code quality.

## 3. Entities
The system utilizes the following main entities:
* **Account:** Represents a single customer's bank account.
* **Bank:** The database holding all accounts.
* **Transaction:** Represents a financial movement (Deposit, Withdraw, Transfer).
* **ATM:** The physical machine interface that users interact with.

## 4. Classes
The system is built using Object-Oriented Programming (OOP) and C++ Templates:
* **`Bank`**: The central database that holds all accounts in a `std::map`. It manages transactions between accounts.
* **`Account`**: Stores the account number, owner name, PIN, balance, and account type.
* **`Transaction` (Abstract Base Class)**: Demonstrates Polymorphism. `Deposit`, `Withdraw`, and `Transfer` inherit from this base class to execute specific money movements.
* **`ATM`**: The physical machine interface. It connects to the `Bank` and manages the current user session.
* **`VoiceGuidance` (Abstract Base Class)**: `EnglishVoice` and `FrenchVoice` inherit from this to provide multi-language text-to-speech.
* **`Validator`**: A static utility class that prevents the program from crashing when a user types invalid input.
* **`Repository<T>`**: A C++ Template class demonstrating generic programming for data storage.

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
// If the user changes language, we swap the pointer dynamically:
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
Our team used a GitHub Projects Kanban board to track progress from "Todo" to "Done."

[INSERT SCREENSHOT OF YOUR GITHUB PROJECT BOARD HERE]

9. Overall Structure & Project Demo
The project is organized into a clean directory structure:

include/ (Header files)

src/ (Source files)

tests/ (Google Test files)

docs/ (Documentation)

[INSERT SCREENSHOT OF YOUR VS CODE FOLDER STRUCTURE HERE]
[INSERT SCREENSHOT OF THE ATM RUNNING IN THE TERMINAL, SHOWING THE MENU]

10. Conclusion
Summary: We successfully built a robust, multi-account C++ ATM application. By dividing the work by architecture (UI vs. Data) and using branches/Pull Requests, we managed a complex codebase, resolved merge conflicts, and achieved a 100% green CI pipeline with passing unit tests.

Future Improvements: If someone wanted to improve this project, the next step would be to add persistent data storage (saving the account balances to a database.txt or SQL file) so that when the program closes, the money doesn't reset. We would also implement a GUI (Graphical User Interface) using a library like Qt instead of the console.

text

### What to do now:
1. Copy the entire block above.
2. Go to GitHub -> `docs/report.md` -> Edit (Pencil icon).
3. Delete everything currently in the file, and paste the block above.
4. Replace the `[INSERT SCREENSHOT...]` lines with your actual images.
5. Commit changes.
