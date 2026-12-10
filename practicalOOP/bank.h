#include <iostream>
#include<string>
using namespace std;

class BankAccount{
    int accountNumber;
    string owner;
    int balance;
    bool frozen;
    
    bool canRecive(int ammount);
    bool canWithdraw(int ammount);


    protected:
    bool credit(int ammount);

    public:
        BankAccount(int number,string name);
        int getAccountNumber();
        string getOwner();
        int getBalance();
        bool isFrozen();
        void freeze();
        void unfreeze();
        void printInfo();
        
        bool deposit(int ammount);
        bool withdraw(int ammount);
        bool transferTo(BankAccount &target,int ammount);
};

class SavingsAccount:public BankAccount{
    int intrestRate;

    public:
    SavingsAccount(int number,string name);
    int getInterestRate();
    bool applyInterest();
};