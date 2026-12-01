#include <gtest/gtest.h>
#include "Bank.h"
#include "Account.h"

// Test 1: Account creation and balance
TEST(BankTest, AccountCreation) {
    Account acc("1001", "Cedrick", "1234", 5000.0, AccountType::Savings);
    EXPECT_EQ(acc.getBalance(), 5000.0);
    EXPECT_EQ(acc.getAccountNumber(), "1001");
}

// Test 2: PIN verification
TEST(BankTest, PinVerification) {
    Account acc("1001", "Cedrick", "1234", 5000.0, AccountType::Savings);
    EXPECT_TRUE(acc.verifyPin("1234"));
    EXPECT_FALSE(acc.verifyPin("9999"));
}

// Test 3: Deposit money
TEST(BankTest, Deposit) {
    Account acc("1001", "Cedrick", "1234", 1000.0, AccountType::Savings);
    EXPECT_TRUE(acc.deposit(500.0));
    EXPECT_EQ(acc.getBalance(), 1500.0);
}

// Test 4: Invalid deposits
TEST(BankTest, InvalidDeposit) {
    Account acc("1001", "Cedrick", "1234", 1000.0, AccountType::Savings);
    EXPECT_FALSE(acc.deposit(0));
    EXPECT_FALSE(acc.deposit(-100));
    EXPECT_EQ(acc.getBalance(), 1000.0);
}

// Test 5: Withdraw money
TEST(BankTest, Withdraw) {
    Account acc("1001", "Cedrick", "1234", 1000.0, AccountType::Savings);
    EXPECT_TRUE(acc.withdraw(300.0));
    EXPECT_EQ(acc.getBalance(), 700.0);
}

// Test 6: Invalid withdrawals
TEST(BankTest, InvalidWithdraw) {
    Account acc("1001", "Cedrick", "1234", 1000.0, AccountType::Savings);
    EXPECT_FALSE(acc.withdraw(0));
    EXPECT_FALSE(acc.withdraw(-100));
    EXPECT_FALSE(acc.withdraw(1500));
    EXPECT_EQ(acc.getBalance(), 1000.0);
}

// Test 7: Bank Transfer
TEST(BankTest, BankTransfer) {
    Bank bank;
    bank.addAccount(Account("1001", "Cedrick", "1234", 1000.0, AccountType::Savings));
    bank.addAccount(Account("1002", "Nathan", "5678", 500.0, AccountType::Current));

    EXPECT_TRUE(bank.transfer("1001", "1002", 200.0));
    
    EXPECT_EQ(bank.findAccount("1001")->getBalance(), 800.0);
    EXPECT_EQ(bank.findAccount("1002")->getBalance(), 700.0);
}