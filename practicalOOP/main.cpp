#include"bank.h"

int main(){
    BankAccount a(101,"Anna");
    BankAccount b(102,"Daivd");
    SavingsAccount s(103,"Mariam");

    a.deposit(500);
    a.withdraw(120);

   

    b.deposit(100);
    a.trasnferTo(b,80);
    b.freeze();
    a.trasnferTo(b,20);
    b.unfreeze();
    s.deposit(1000);
    s.applyIntrest();

    s.printInfo();

}