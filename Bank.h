// Bank.h - Bank class: holds all data and does all banking operations
#ifndef BANK_H
#define BANK_H

#include "Customer.h"
#include "Account.h"
#include "Transaction.h"

const int MAX_CUSTOMERS = 100, MAX_ACCOUNTS = 100, MAX_TRANS = 1000;

class Bank {
private:
    Customer customers[MAX_CUSTOMERS];       // arrays of structures
    Account accounts[MAX_ACCOUNTS];          // always kept in account-number order
    Transaction* transactions = nullptr;     // dynamic array (new / delete[])
    int customerCount = 0, accountCount = 0, transCount = 0, nextTransId = 1001;

    int findCustomerIndex(int id) const;     // linear search, -1 if not found
    int findAccountIndex(int accNo) const;   // binary search, -1 if not found
    Account* getAccount(int accNo);          // pointer to the account, or nullptr
    int nextAccountNo() const;
    int nextCustomerId() const;
    void addTransaction(int accNo, TransType type, double amount, double balanceAfter);
    void removeAccountAt(int index);
    void createSampleData();                 // 20 customers, 30 accounts
    void changeBalance(int accNo, bool isDeposit);   // deposit and withdraw share this

public:
    Bank();
    ~Bank();
    Bank(const Bank&) = delete;              // a Bank cannot be copied (it owns dynamic memory)
    Bank& operator=(const Bank&) = delete;

    void loadData();
    void saveData() const;
    string summary() const;                  // live bank totals as one line
    string ownerName(int custId) const;
    double totalBalance(int custId) const;   // live balance of all accounts of a customer

    void addCustomer();
    void searchCustomer() const;
    void updateCustomer();
    void deleteCustomer();
    void viewAllCustomers() const;
    void showCustomersSortedByName() const;  // bubble sort

    void openAccount();
    void searchAccount() const;
    void closeAccount();
    void deleteAccount();
    void viewAllAccounts() const;
    void showAccountsSortedByBalance() const;   // insertion sort

    void depositMoney(int accNo) { changeBalance(accNo, true); }
    void withdrawMoney(int accNo) { changeBalance(accNo, false); }
    void transferMoney(int fromAccNo);
    void showHistory(int accNo) const;
    void viewAllTransactions() const;
    void showStatistics() const;

    bool adminLogin() const;
    int customerLogin() const;               // returns customer ID, or -1 if login failed
    int showCustomerAccounts(int custId) const;   // returns how many accounts were shown
    bool ownsAccount(int accNo, int custId) const;
    int countAccounts(int custId) const;
    int firstAccountNo(int custId) const;    // -1 if the customer has no account
    void showProfile(int custId) const;
    void changePassword(int custId);
};

#endif
