#include"bank.h"


BankAccount::BankAccount(int number,string name){
    this->accountNumber=number;
    this->owner=name;
    this->balance=0;
    this->frozen=false;
}

int BankAccount::getAccountNumber(){
    return this->accountNumber;
}

string BankAccount::getOwner(){
    return this->owner;
}



int BankAccount::getBalance(){
    return this->balance;
}


bool BankAccount::isFrozen(){
    return this->frozen;
}


void BankAccount::freeze(){
    this->frozen=true;
}


void BankAccount::unfreeze(){
    this->frozen=false;
}

bool BankAccount::canRecive(int ammount){
    if (this->frozen || ammount<=0 || ammount > 1000000 - this->balance) return false;
    return true;
}

bool BankAccount::canWithdraw(int ammount){
    if (this->frozen || ammount<=0 || ammount>balance) return false;
    return true;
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

bool BankAccount::transferTo(BankAccount& target,int ammount){
    if (target.accountNumber==this->accountNumber || !this->canWithdraw(ammount) || !target.canRecive(ammount)) return false;
    this->balance-=ammount;
    target.balance+=ammount;
    return true;

}


SavingsAccount::SavingsAccount(int number,string name):BankAccount(number,name){
        this->intrestRate=5;
}


int SavingsAccount::getInterestRate(){
    return this->intrestRate;
}


bool SavingsAccount::applyInterest(){
    int newBal=this->getBalance()*this->intrestRate/100;
    if (!this->credit(newBal) || this->intrestRate==0 || newBal>1000000) return false;
    this->deposit(newBal-getBalance());
    return true;
}


void BankAccount::printInfo() {
    cout << "Account: " << accountNumber << '\n'
         << "Owner: " << owner << '\n'
         << "Balance: " << balance << " GEL\n"
         << "Status: " << (frozen ? "FROZEN" : "ACTIVE") << '\n';

}