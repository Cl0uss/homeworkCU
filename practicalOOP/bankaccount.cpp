#include  "bank.h"

BankAccount::BankAccount(int number,string name){
    accountNumber = number;
    owner = name;
    balance = 0;
    frozen = false;
}

BankAccount::canReceive(int amount) const{
    if(amount>0&&amount<=1000000)
        return true;
    else
        return false;
}
BankAccount::canWithdraw(int amount) const{
    if(amount>0&&amount<=balance)
        return true;
    else
        return false;
}

BankAccount::credit(int amount){
    if(canRecive(int amount) == true){
        
    }
}









