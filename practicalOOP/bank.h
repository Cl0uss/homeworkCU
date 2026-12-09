#include <iostream>
#include <string>

using namespace std;

class BankAccount {
private:
    int accountNumber;
    string owner;
    int balance;
    bool frozen;

public:
    BankAccount(int number, string name);
    int getAccountNumber();
    string getOwner();
    int getBalance();
    bool isFrozen();

private:
    bool canReceive(int amount);
    bool canWithdraw(int amount);
protected:
    bool credit(int amount);
public:
    bool deposit(int amount);
    bool withdraw(int amount);
    bool transferTo(BankAccount &target, int amount);
    void printInfo();
    void freeze();
    void unfreeze();
};


class SavingsAccount : public BankAccount {
private:
    int interestRate;
public:
    SavingsAccount(int number, string name);
    int getInterestRate();
    bool applyInterest();
};
