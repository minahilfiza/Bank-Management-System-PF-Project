// Transaction.cpp - Transaction functions
#include "Transaction.h"
#include "Customer.h"            // for colors, money() and splitLine()
#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <ctime>
using namespace std;

string transTypeName(TransType t) { const char* names[] = {"", "Deposit", "Withdraw", "Transfer Out", "Transfer In"}; return names[t]; }

// Live date and time, like 2026-12-08 14:25
string currentDate() {
    time_t now = time(0);
    tm timeInfo;
#ifdef _WIN32
    localtime_s(&timeInfo, &now);        // Visual Studio / Windows version
#else
    localtime_r(&now, &timeInfo);        // Linux / Mac version
#endif
    char buffer[20];
    strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M", &timeInfo);
    return string(buffer);
}

void displayTransactionHeader() {
    setColor(COL_CYAN);
    cout << left << setw(8) << "TransID" << setw(8) << "AccNo" << setw(15) << "Type" << setw(14) << "Amount" << setw(14) << "Balance" << "Date\n" << string(75, '-') << "\n";
    setColor(COL_RESET);
}

void displayTransaction(const Transaction& t) {
    setColor(t.type == DEPOSIT || t.type == TRANSFER_IN ? COL_GREEN : COL_RED);   // money in = green, money out = red
    cout << left << setw(8) << t.transId << setw(8) << t.accNo << setw(15) << transTypeName(t.type)
         << setw(14) << t.amount << setw(14) << t.balanceAfter << t.date << "\n";
    setColor(COL_RESET);
}

// File format: transId|accNo|type|amount|balanceAfter|date
string transactionToLine(const Transaction& t) {
    return to_string(t.transId) + "|" + to_string(t.accNo) + "|" + to_string((int)t.type) + "|" + money(t.amount) + "|" + money(t.balanceAfter) + "|" + t.date;
}

Transaction transactionFromLine(const string& line) {
    vector<string> p = splitLine(line, 6);
    Transaction t;
    t.transId = atoi(p[0].c_str());
    t.accNo = atoi(p[1].c_str());
    t.type = (TransType)atoi(p[2].c_str());
    t.amount = atof(p[3].c_str());
    t.balanceAfter = atof(p[4].c_str());
    t.date = p[5];
    if (t.type < DEPOSIT || t.type > TRANSFER_IN) t.type = DEPOSIT;   // protect against a damaged file
    return t;
}
