#include "../bank.h"
#include <sstream>
using namespace std;

// A small test helper. Returns 1 on failure, 0 on success.
int check(bool condition, string label) {
    if (condition) {
        cout << "PASS: " << label << '\n';
        return 0;
    }
    cout << "FAIL: " << label << '\n';
    return 1;
}

int main() {
    BankAccount a(101, "Anna");
    BankAccount b(102, "David");
    SavingsAccount s(103, "Mariam");
    int failures = 0;

    cout << "=== TEST A: BASIC OPERATIONS ===\n";
    failures += check(a.getAccountNumber() == 101 && a.getOwner() == "Anna" &&
                      a.getBalance() == 0 && !a.isFrozen(), "New account");
    failures += check(a.deposit(500) && a.getBalance() == 500, "Deposit 500");
    failures += check(!a.deposit(-10) && a.getBalance() == 500, "Reject negative deposit");
    failures += check(!a.deposit(0) && a.getBalance() == 500, "Reject zero deposit");
    failures += check(a.withdraw(120) && a.getBalance() == 380, "Withdraw 120");
    failures += check(!a.withdraw(400) && a.getBalance() == 380, "Reject insufficient funds");
    failures += check(!a.withdraw(0) && a.getBalance() == 380, "Reject zero withdrawal");
    failures += check(!a.withdraw(-10) && a.getBalance() == 380, "Reject negative withdrawal");
    a.freeze();
    failures += check(a.isFrozen(), "Freeze account");
    failures += check(!a.deposit(20) && !a.withdraw(20) && a.getBalance() == 380,
                      "Reject frozen transactions");
    a.unfreeze();
    failures += check(!a.isFrozen(), "Unfreeze account");
    failures += check(b.deposit(100) && b.getBalance() == 100, "Fund second account");

    cout << "\n=== TEST B: TRANSFERS ===\n";
    failures += check(a.transferTo(b, 80) && a.getBalance() == 300 && b.getBalance() == 180,
                      "Transfer 80");
    b.freeze();
    failures += check(!a.transferTo(b, 20) && a.getBalance() == 300 && b.getBalance() == 180,
                      "Reject frozen receiver");
    b.unfreeze();
    a.freeze();
    failures += check(!a.transferTo(b, 20) && a.getBalance() == 300 && b.getBalance() == 180,
                      "Reject frozen sender");
    a.unfreeze();
    failures += check(!a.transferTo(a, 20) && a.getBalance() == 300, "Reject self-transfer");
    failures += check(!a.transferTo(b, 301) && a.getBalance() == 300 && b.getBalance() == 180,
                      "Reject insufficient funds");
    failures += check(!a.transferTo(b, 0) && a.getBalance() == 300 && b.getBalance() == 180,
                      "Reject zero transfer");
    failures += check(!a.transferTo(b, -10) && a.getBalance() == 300 && b.getBalance() == 180,
                      "Reject negative transfer");

    cout << "\n=== TEST C: SAVINGS AND LIMITS ===\n";
    failures += check(s.getInterestRate() == 5 && !s.applyInterest(), "Zero balance earns no interest");
    failures += check(s.deposit(1000) && s.getBalance() == 1000, "Savings deposit");
    failures += check(s.applyInterest() && s.getBalance() == 1050, "Apply 5% interest");
    s.freeze();
    failures += check(!s.applyInterest() && s.getBalance() == 1050, "Reject frozen interest");
    s.unfreeze();

    BankAccount full(104, "Limit test");
    failures += check(full.deposit(1000000) && full.getBalance() == 1000000, "Reach balance limit");
    failures += check(!full.deposit(1) && full.getBalance() == 1000000, "Reject over-limit deposit");
    failures += check(!a.transferTo(full, 1) && a.getBalance() == 300 && full.getBalance() == 1000000,
                      "Reject over-limit transfer");

    failures += check(s.getAccountNumber() == 103 && s.getOwner() == "Mariam" && !s.isFrozen(),
                      "Savings constructor forwards arguments");
    BankAccount same(101, "Duplicate number");
    failures += check(!a.transferTo(same, 1) && a.getBalance() == 300 && same.getBalance() == 0,
                      "Reject equal account numbers");
    SavingsAccount tiny(105, "Tiny");
    failures += check(tiny.deposit(19) && !tiny.applyInterest() && tiny.getBalance() == 19,
                      "Round fractional interest down");
    SavingsAccount capped(106, "Capped");
    failures += check(capped.deposit(1000000) && !capped.applyInterest() && capped.getBalance() == 1000000,
                      "Reject interest above limit");
    ostringstream report;
    streambuf *old = cout.rdbuf(report.rdbuf());
    a.printInfo();
    a.freeze();
    a.printInfo();
    a.unfreeze();
    cout.rdbuf(old);
    failures += check(report.str() == "Account: 101\nOwner: Anna\nBalance: 300 GEL\nStatus: ACTIVE\n"
                      "Account: 101\nOwner: Anna\nBalance: 300 GEL\nStatus: FROZEN\n", "Account report format");

    cout << "\n=== FINAL ACCOUNT REPORT ===\n";
    a.printInfo();
    cout << '\n';
    b.printInfo();
    cout << '\n';
    s.printInfo();
    cout << "\nFailed tests: " << failures << '\n';
    if (failures == 0) {
        cout << "All tests passed.\n";
        return 0;
    }
    return 1;
}
