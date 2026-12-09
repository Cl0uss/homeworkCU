#include"bank.h"


BankAccount::BankAccount(int number,string name){
    this->accountNumber=number;
    this->owner=name;
    this->frozen=false;
}

int BankAccount::getAccountNumber(){
    return this->accountNumber;
}


int BankAccount::getBalance(){
    return this->balance;
}


bool BankAccount::isfrozen(){
    return this->frozen;
}


void BankAccount::freeze(){
    this->frozen=true;
}


void BankAccount::unfreeze(){
    this->frozen=false;
}

bool BankAccount::canRecive(int ammount){
    if (this->frozen || ammount<=0 || ammount<=1000000-this->balance) return false;
    return true;
}

bool BankAccount::canWithdraw(int ammount){
    if (this->frozen || ammount<=0 || ammount>balance) return false;
}

bool BankAccount::credit(int ammount){
    bool status=this->canRecive(ammount);
    if (!status) return false;
    this->balance+=ammount;
    return true;
}


bool BankAccount::deposit(int ammount){
    return this->credit(ammount);
}

bool BankAccount::withdraw(int ammount){
    bool status=this->canWithdraw(ammount);
    if (!status) return false;
    this->balance-=ammount;
    return true;
}

bool BankAccount::trasnferTo(BankAccount& target,int ammount){
    if (target.accountNumber==this->accountNumber || !this->canWithdraw(ammount) || !target.canRecive(ammount)) return false;
    this->balance-=ammount;
    target.balance+=ammount;
    return true;

}