#include <string>
#include <iostream>

using namespace std;

class BankAccount
{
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

    int getAccountNumber();
    string getOwner();
    int getBalance();
    bool isFrozen();
    void freeze();
    void unfreeze();
    bool deposit(int amount);
    bool withdraw(int amount);
    bool transferTo(BankAccount &target, int amount);
    void printInfo();
};

class SavingsAccount : public BankAccount
{
private:
    int interestRate;

public:
    SavingsAccount(int number, string name);
    int getInterestRate();
    bool applyInterest();
};
