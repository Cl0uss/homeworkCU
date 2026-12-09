#include <iostream>
#include "bank.h"
using namespace std;



BankAccount::BankAccount(int number, string name) {
    accountNumber = number;
    owner = name;
    balance =  0;
    frozen = false;
}

SavingsAccount::SavingsAccount(int number, string name) : BankAccount(number, name) { //the bankaccount part was written by ai lowkey, I don't know how to inherit
    interestRate = 5;
}


int BankAccount::getAccountNumber(){
    return accountNumber;
}

string BankAccount::getOwner(){
    return owner;
}

int BankAccount::getBalance(){
    return balance;
}

bool BankAccount::isFrozen(){
    return frozen;
}

bool BankAccount::canReceive(int amount){
    if(!frozen && (amount > 0) && (amount <= 1000000)){
        return true;
    }
    else{
        return false;
    }
}
bool BankAccount::canWithdraw(int amount){
    if(!frozen && (amount < balance) && (amount > 0)){
        return true;
    }
    else{
        return false;
    }
}

bool BankAccount::credit(int amount){
    if(canReceive(amount)){
        balance += amount;
        return true;
    }
    else{
        return false;
    }
}

void BankAccount::freeze(){
    frozen = true;
}
void BankAccount::unfreeze(){
    frozen = false;
}

bool BankAccount::deposit(int amount){
    return(credit(amount));
}

bool BankAccount::withdraw(int amount){
    if(canWithdraw(amount)){
        balance -= amount;
        return true;
    }
    else{
        return false;
    }
}

bool BankAccount::transferTo(BankAccount &target, int amount){
    if(  !((this -> owner) == target.owner) && (amount < balance) && canWithdraw(amount) && target.canReceive(amount)){
        balance -= amount;
        target.balance += amount;
        return true;
    }
    else{
        return false;
    }
}


void BankAccount::printInfo(){
    cout << "Account: " << accountNumber;
    cout << "Owner: " << owner;
    cout << "Balance: " << balance << " GEL";
    if(!frozen){
        cout << "Status: ACTIVE";
    }
    else{
        cout << "Status: FROZEN";
    }
}



int SavingsAccount::getInterestRate(){
    return interestRate;
}

bool SavingsAccount::applyInterest() {
    int interestToAdd = (getBalance() * interestRate) / 100;
    if(interestToAdd > 0){
        return credit(interestToAdd);
    }
    else{
        return false;
    }
}

