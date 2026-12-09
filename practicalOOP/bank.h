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
        bool isfrozen();
        void freeze();
        void unfreeze();

        
        bool deposit(int ammount);
        bool withdraw(int ammount);
        bool trasnferTo(BankAccount &target,int ammount);
};

class SavingsAccount{


};