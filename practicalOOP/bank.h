#include <iostream>
#include <string>
using namespace std;

class BankAccount{
    private:
    int accountNumber;
    string owner;
    int balance;
    bool frozen;

    bool canReceive(int amount) const;
    bool canWithdraw (int amount)const;

protected:
bool credit(int amount);

    public:
    BankAccount(int number,string name){
int getAccountNumber() const;
string getOwner() const;
int getBalance() const;
bool isFrozen() 

void freeze();
void unfreeze();

bool deposit





    } 


};








