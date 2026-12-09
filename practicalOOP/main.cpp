#include <iostream>
#include <iomanip>
#include "bank.h"

int main() {
    BankAccount a(101, "Anna");
    BankAccount b(102, "David");
    SavingsAccount s(103, "Mariam");

    std::cout << std::boolalpha;
    std::cout << std::fixed << std::setprecision(2);

    a.deposit(500);
    a.withdraw(120);
    std::cout << "Step 1 -> Anna (a) balance: " << a.getBalance() 
              << " (Expected: 380.00)\n";

    b.deposit(100);
    a.transferTo(b, 80);
    std::cout << "Step 2 -> Anna (a) balance: " << a.getBalance() 
              << " (Expected: 300.00), David (b) balance: " << b.getBalance() 
              << " (Expected: 180.00)\n";

    b.freeze();
    bool transferSuccess = a.transferTo(b, 20);
    std::cout << "Step 3 -> Transfer while frozen: " << transferSuccess 
              << " (Expected: false)\n";
    std::cout << "          Anna (a) balance: " << a.getBalance() 
              << " (Expected: 300.00), David (b) balance: " << b.getBalance() 
              << " (Expected: 180.00)\n";

    b.unfreeze();
    std::cout << "Step 4 -> David's account unfrozen.\n";

    s.deposit(1000);
    s.applyInterest();
    std::cout << "Step 5 -> Mariam (s) balance: " << s.getBalance() 
              << " (Expected: 1050.00)\n";

    return 0;
}
