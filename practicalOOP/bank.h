
#ifndef BANK_H
#define BANK_H

#include <iostream>
#include <string>

using namespace std;

class BankAccount {
private:
    int accountNumber;
    string owner;
    int balance;
    bool frozen;

    bool canReceive(int amount);
    bool canWithdraw(int amount);

protected:
    bool credit(int amount);

public:
    BankAccount(int number, string name);

    // Getters and states
    int getAccountNumber();
    string getOwner();
    int getBalance();
    bool isFrozen();

    void printInfo();

    void freeze();
    void unfreeze();

    // Basic operations
    bool deposit(int amount);
    bool withdraw(int amount);
    bool transferTo(BankAccount &target, int amount);
};

class SavingsAccount : public BankAccount {
private:
    int interestRate;

public:
    SavingsAccount(int number, string name);

    int getInterestRate();
    bool applyInterest();
};

#endif
