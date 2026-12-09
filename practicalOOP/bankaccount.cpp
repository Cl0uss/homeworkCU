#include "bank.h"

using namespace std;

BankAccount::BankAccount(int number, string name)
{
    accountNumber = number;
    owner = name;
    balance = 0;
    frozen = false;
}

int BankAccount::getAccountNumber()
{
    return accountNumber;
}

string BankAccount::getOwner()
{
    return owner;
}

int BankAccount::getBalance()
{
    return balance;
}

bool BankAccount::isFrozen()
{
    return frozen;
}

void BankAccount::freeze()
{
    frozen = true;
}

void BankAccount::unfreeze()
{
    frozen = false;
}

bool BankAccount::canReceive(int amount)
{
    return !frozen && amount > 0 && amount <= 1000000 - balance;
}

bool BankAccount::canWithdraw(int amount)
{
    return !frozen && amount > 0 && amount <= balance;
}

bool BankAccount::credit(int amount)
{
    if (!canReceive(amount))
    {
        return false;
    }
    balance += amount;
    return true;
}

bool BankAccount::deposit(int amount)
{
    return credit(amount);
}

bool BankAccount::withdraw(int amount)
{
    if (!canWithdraw(amount))
    {
        return false;
    }
    balance -= amount;
    return true;
}

bool BankAccount::transferTo(BankAccount &target, int amount)
{
    if (accountNumber == target.accountNumber || !canWithdraw(amount) || !target.canReceive(amount))
    {
        return false;
    }

    balance -= amount;
    target.balance += amount;
    return true;
}

SavingsAccount::SavingsAccount(int number, string name) : BankAccount(number, name)
{
    interestRate = 5;
}

int SavingsAccount::getInterestRate()
{
    return interestRate;
}

bool SavingsAccount::applyInterest()
{
    int interest = getBalance() * interestRate / 100;
    return credit(interest);
}

void BankAccount::printInfo()
{
    cout << "Account: " << accountNumber << '\n';
    cout << "Owner: " << owner << '\n';
    cout << "Balance: " << balance << " GEL\n";
    cout << "Status: " << (frozen ? "FROZEN" : "ACTIVE") << '\n';
}
