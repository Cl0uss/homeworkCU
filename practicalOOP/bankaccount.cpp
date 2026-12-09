
#include "bank.h"

BankAccount::BankAccount(int number, string name) {
    accountNumber = number;
    owner = name;
    balance = 0;
    frozen = false;
}

// GETTERS

int BankAccount::getAccountNumber() {
    return accountNumber;
}

string BankAccount::getOwner() {
    return owner;
}

int BankAccount::getBalance() {
    return balance;
}

bool BankAccount::isFrozen() {
    return frozen;
}

// FREEZE AND UNFREEZE

void BankAccount::freeze() {
    frozen = true;
}

void BankAccount::unfreeze() {
    frozen = false;
}

// ACCOUNT INFORMATION

void BankAccount::printInfo() {
    cout << "Account: " << accountNumber << endl;
    cout << "Owner: " << owner << endl;
    cout << "Balance: " << balance << " GEL" << endl;
    cout << "Status: " << (frozen ? "FROZEN" : "ACTIVE") << endl;
}

// VALIDATION

bool BankAccount::canReceive(int amount) {
    return amount > 0 &&
           !frozen &&
           amount <= 1000000 - balance;
}

bool BankAccount::canWithdraw(int amount) {
    return amount > 0 &&
           amount <= balance &&
           !frozen;
}

// CREDIT

bool BankAccount::credit(int amount) {
    if (!canReceive(amount)) {
        return false;
    }

    balance += amount;
    return true;
}

// DEPOSIT

bool BankAccount::deposit(int amount) {
    return credit(amount);
}

// WITHDRAW

bool BankAccount::withdraw(int amount) {
    if (!canWithdraw(amount)) {
        return false;
    }

    balance -= amount;
    return true;
}

// TRANSFER

bool BankAccount::transferTo(BankAccount &target, int amount) {

    if (accountNumber == target.accountNumber) {
        return false;
    }

    if (!canWithdraw(amount)) {
        return false;
    }

    if (!target.canReceive(amount)) {
        return false;
    }

    balance -= amount;

    target.credit(amount);

    return true;
}

// SAVINGS ACCOUNT

SavingsAccount::SavingsAccount(int number, string name)
    : BankAccount(number, name) {

    interestRate = 5;
}

int SavingsAccount::getInterestRate() {
    return interestRate;
}

// APPLY INTEREST

bool SavingsAccount::applyInterest() {

    if (isFrozen()) {
        return false;
    }

    int currentBalance = getBalance();

    if (currentBalance == 0) {
        return false;
    }

    int interest = currentBalance * interestRate / 100;

    if (interest <= 0) {
        return false;
    }

    return credit(interest);
}
