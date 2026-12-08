// Account.h - Account structure, enumerated types and account functions
#ifndef ACCOUNT_H
#define ACCOUNT_H

#include <string>
using namespace std;

enum AccountType { SAVINGS = 1, CURRENT = 2, FIXED = 3 };   // enumerated types
enum AccountStatus { ACTIVE = 1, CLOSED = 2 };

struct Account {
    int accNo = 0;
    int customerId = 0;                // owner of the account
    AccountType type = SAVINGS;
    double balance = 0;
    AccountStatus status = ACTIVE;
};

string typeName(AccountType t);        // "Savings", "Current" or "Fixed"
string statusName(AccountStatus s);    // "Active" or "Closed"
double minBalance(AccountType t);      // minimum balance rule of each type

void displayAccountHeader();
void displayAccount(const Account& a);                           // overloaded: without owner name
void displayAccount(const Account& a, const string& ownerName);  // overloaded: with owner name

// The account is passed by reference, so the real balance changes. They return true if it worked.
bool deposit(Account& a, double amount);
bool withdraw(Account& a, double amount);

string accountToLine(const Account& a);        // for saving to file
Account accountFromLine(const string& line);   // for loading from file

#endif
