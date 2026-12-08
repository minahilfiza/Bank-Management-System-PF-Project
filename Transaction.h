// Transaction.h - Transaction structure and transaction functions
#ifndef TRANSACTION_H
#define TRANSACTION_H

#include <string>
using namespace std;

enum TransType { DEPOSIT = 1, WITHDRAW = 2, TRANSFER_OUT = 3, TRANSFER_IN = 4 };

struct Transaction {
    int transId = 0;
    int accNo = 0;                 // account the transaction belongs to
    TransType type = DEPOSIT;
    double amount = 0;
    double balanceAfter = 0;       // balance after the transaction
    string date;
};

string transTypeName(TransType t);
string currentDate();              // live date and time as text
void displayTransactionHeader();
void displayTransaction(const Transaction& t);
string transactionToLine(const Transaction& t);
Transaction transactionFromLine(const string& line);

#endif
