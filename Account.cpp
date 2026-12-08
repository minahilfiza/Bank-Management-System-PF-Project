// Account.cpp - Account functions
#include "Account.h"
#include "Customer.h"            // for colors, money() and splitLine()
#include <iostream>
#include <iomanip>
#include <cstdlib>
using namespace std;

string typeName(AccountType t) { const char* names[] = {"", "Savings", "Current", "Fixed"}; return names[t]; }
string statusName(AccountStatus s) { return s == ACTIVE ? "Active" : "Closed"; }
double minBalance(AccountType t) { const double rules[] = {0, 500, 0, 1000}; return rules[t]; }   // Savings 500, Current 0, Fixed 1000

void displayAccountHeader() {
    setColor(COL_CYAN);
    cout << left << setw(10) << "AccNo" << setw(10) << "CustID" << setw(10) << "Type" << setw(14) << "Balance" << setw(10) << "Status" << "Owner\n" << string(70, '-') << "\n";
    setColor(COL_RESET);
}

void displayAccount(const Account& a, const string& ownerName) {
    if (a.status == CLOSED) setColor(COL_RED);       // closed accounts are shown in red
    cout << left << setw(10) << a.accNo << setw(10) << a.customerId << setw(10) << typeName(a.type)
         << setw(14) << a.balance << setw(10) << statusName(a.status) << ownerName << "\n";
    setColor(COL_RESET);
}

void displayAccount(const Account& a) { displayAccount(a, ""); }   // calls the other version

bool deposit(Account& a, double amount) {
    if (a.status == CLOSED || amount <= 0) return false;
    a.balance += amount;
    return true;
}

bool withdraw(Account& a, double amount) {
    if (a.status == CLOSED || amount <= 0 || a.balance - amount < minBalance(a.type)) return false;   // minimum balance rule
    a.balance -= amount;
    return true;
}

// File format: accNo|customerId|type|balance|status
string accountToLine(const Account& a) {
    return to_string(a.accNo) + "|" + to_string(a.customerId) + "|" + to_string((int)a.type) + "|" + money(a.balance) + "|" + to_string((int)a.status);
}

Account accountFromLine(const string& line) {
    vector<string> p = splitLine(line, 5);
    Account a;
    a.accNo = atoi(p[0].c_str());
    a.customerId = atoi(p[1].c_str());
    a.type = (AccountType)atoi(p[2].c_str());
    a.balance = atof(p[3].c_str());
    a.status = (AccountStatus)atoi(p[4].c_str());
    if (a.type < SAVINGS || a.type > FIXED) a.type = SAVINGS;   // protect against a damaged file
    return a;
}
