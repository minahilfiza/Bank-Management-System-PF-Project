// Bank.cpp - banking operations, searching, sorting and file handling
#include "Bank.h"
#include <iostream>
#include <iomanip>
#include <fstream>
#include <cctype>
#ifdef _WIN32
#include <direct.h>              // _mkdir on Windows
#else
#include <sys/stat.h>            // mkdir on Linux / Mac
#endif
using namespace std;

// Lowercase copy of a text, so searching ignores capital letters
static string toLower(string s) {
    for (size_t i = 0; i < s.size(); i++) s[i] = tolower((unsigned char)s[i]);
    return s;
}

// One line of the statistics page: yellow label, normal value
static void statLine(const string& label, const string& value) {
    setColor(COL_YELLOW);
    cout << left << setw(26) << label;
    setColor(COL_RESET);
    cout << value << "\n";
}

// Reads all non-empty lines of a text file
static vector<string> readLines(const string& path) {
    vector<string> lines;
    ifstream file(path);
    string line;
    while (getline(file, line)) if (!line.empty()) lines.push_back(line);
    return lines;
}

Bank::Bank() { transactions = new Transaction[MAX_TRANS]; }   // dynamic memory
Bank::~Bank() { delete[] transactions; }                      // free it again

// ================= File handling =================

// Every change saves all three files (they are small)
void Bank::saveData() const {
    ofstream c("Data/customers.txt"), a("Data/accounts.txt"), t("Data/transactions.txt");
    if (!c || !a || !t) { printError("Cannot write the Data files (does the Data folder exist?)"); return; }
    for (int i = 0; i < customerCount; i++) c << customerToLine(customers[i]) << "\n";
    for (int i = 0; i < accountCount; i++) a << accountToLine(accounts[i]) << "\n";
    for (int i = 0; i < transCount; i++) t << transactionToLine(transactions[i]) << "\n";
}

// Reads the data files. If customers.txt is missing, sample data is created.
void Bank::loadData() {
#ifdef _WIN32
    _mkdir("Data");              // create the Data folder if it does not exist
#else
    mkdir("Data", 0777);
#endif
    ifstream test("Data/customers.txt");
    if (!test) {
        printWarning("No data files found. Creating sample data (20 customers, 30 accounts)...");
        createSampleData();
        saveData();
        return;
    }
    vector<string> lines = readLines("Data/customers.txt");
    for (size_t i = 0; i < lines.size() && customerCount < MAX_CUSTOMERS; i++) customers[customerCount++] = customerFromLine(lines[i]);
    lines = readLines("Data/accounts.txt");
    for (size_t i = 0; i < lines.size() && accountCount < MAX_ACCOUNTS; i++) accounts[accountCount++] = accountFromLine(lines[i]);
    lines = readLines("Data/transactions.txt");
    for (size_t i = 0; i < lines.size() && transCount < MAX_TRANS; i++) {
        transactions[transCount] = transactionFromLine(lines[i]);
        if (transactions[transCount].transId >= nextTransId) nextTransId = transactions[transCount].transId + 1;
        transCount++;
    }
    printSuccess("Data loaded: " + to_string(customerCount) + " customers, " + to_string(accountCount) + " accounts, " + to_string(transCount) + " transactions.");
}

// Builds 20 customers (IDs 101-120) and 30 accounts (5001-5030)
void Bank::createSampleData() {
    string names[20] = {"Ali Khan", "Sara Ahmed", "Usman Tariq", "Ayesha Noor", "Hamza Malik", "Fatima Zahra", "Bilal Hussain",
                        "Hira Shah", "Zain Abbas", "Maryam Iqbal", "Omar Farooq", "Noor Fatima", "Hassan Raza", "Iqra Aslam",
                        "Talha Mehmood", "Sana Javed", "Daniyal Butt", "Amna Siddiqui", "Faisal Rauf", "Laiba Anwar"};
    string cities[5] = {"Rawalpindi", "Lahore", "Karachi", "Islamabad", "Peshawar"};
    for (int i = 0; i < 20; i++) {
        customers[i].id = 101 + i;
        customers[i].name = names[i];
        customers[i].phone = "0300" + to_string(1000000 + i * 37193);
        customers[i].city = cities[i % 5];
        customers[i].password = "pass" + to_string(101 + i);       // e.g. pass101
    }
    customerCount = 20;
    for (int i = 0; i < 30; i++) {
        accounts[i].accNo = 5001 + i;
        accounts[i].customerId = 101 + (i % 20);                   // 20 customers get one account, 10 get a second
        accounts[i].type = (AccountType)((i % 3) + 1);
        accounts[i].balance = 1000 + (i * 3700) % 50000;
        addTransaction(accounts[i].accNo, DEPOSIT, accounts[i].balance, accounts[i].balance);
    }
    accountCount = 30;
}

// ================= Helpers =================

int Bank::findCustomerIndex(int id) const {
    for (int i = 0; i < customerCount; i++)          // linear search
        if (customers[i].id == id) return i;
    return -1;
}

int Bank::findAccountIndex(int accNo) const {        // binary search (accounts are in order)
    int low = 0, high = accountCount - 1;
    while (low <= high) {
        int mid = (low + high) / 2;
        if (accounts[mid].accNo == accNo) return mid;
        if (accounts[mid].accNo < accNo) low = mid + 1; else high = mid - 1;
    }
    return -1;
}

Account* Bank::getAccount(int accNo) {
    int index = findAccountIndex(accNo);
    return index == -1 ? nullptr : &accounts[index];
}

string Bank::ownerName(int custId) const {
    int index = findCustomerIndex(custId);
    return index == -1 ? "Unknown" : customers[index].name;
}

int Bank::nextAccountNo() const { return accountCount == 0 ? 5001 : accounts[accountCount - 1].accNo + 1; }

int Bank::nextCustomerId() const {                   // highest ID + 1 (the first customer gets 101)
    int highest = 100;
    for (int i = 0; i < customerCount; i++) if (customers[i].id > highest) highest = customers[i].id;
    return highest + 1;
}

void Bank::addTransaction(int accNo, TransType type, double amount, double balanceAfter) {
    if (transCount >= MAX_TRANS) { printWarning("Transaction storage is full!"); return; }
    Transaction t;
    t.transId = nextTransId++;
    t.accNo = accNo;
    t.type = type;
    t.amount = amount;
    t.balanceAfter = balanceAfter;
    t.date = currentDate();
    transactions[transCount++] = t;
}

// Deletes an account and its transactions by shifting the later items to the left
void Bank::removeAccountAt(int index) {
    int kept = 0;
    for (int i = 0; i < transCount; i++)
        if (transactions[i].accNo != accounts[index].accNo) transactions[kept++] = transactions[i];
    transCount = kept;
    for (int i = index; i < accountCount - 1; i++) accounts[i] = accounts[i + 1];
    accountCount--;
}

// ================= Live information =================

string Bank::summary() const {
    double total = 0;
    for (int i = 0; i < accountCount; i++) total += accounts[i].balance;
    return to_string(customerCount) + " customers | " + to_string(accountCount) + " accounts | Money in bank: " + money(total);
}

double Bank::totalBalance(int custId) const {
    double total = 0;
    for (int i = 0; i < accountCount; i++) if (accounts[i].customerId == custId) total += accounts[i].balance;
    return total;
}

// ================= Customer management =================

void Bank::addCustomer() {
    if (customerCount >= MAX_CUSTOMERS) { printError("Customer list is full!"); return; }
    printTitle("Add New Customer");
    int id = nextCustomerId();                       // the ID is made automatically
    printColored(COL_YELLOW, "  Customer ID (automatic): " + to_string(id));
    customers[customerCount++] = inputCustomer(id);
    saveData();
    printSuccess("Customer added successfully! Customer ID = " + to_string(id));
}

void Bank::searchCustomer() const {
    printTitle("Search Customer");
    cout << "  1. By ID\n  2. By name\n";
    vector<int> found;                               // STL vector: positions of the matches
    if (readInt("  Choice: ", 1, 2) == 1) {
        int index = findCustomerIndex(readInt("  Enter ID: ", 1, 99999));
        if (index != -1) found.push_back(index);
    } else {
        string key = toLower(readText("  Enter name (or part of it): "));
        for (int i = 0; i < customerCount; i++)
            if (toLower(customers[i].name).find(key) != string::npos) found.push_back(i);
    }
    if (found.empty()) { printError("No customer found."); return; }
    displayCustomerHeader();
    for (size_t i = 0; i < found.size(); i++) displayCustomer(customers[found[i]]);
    if (found.size() == 1) {                         // one result: also show its accounts
        printColored(COL_YELLOW, "\nAccounts of this customer:");
        showCustomerAccounts(customers[found[0]].id);
    }
}

void Bank::updateCustomer() {
    printTitle("Update Customer");
    int index = findCustomerIndex(readInt("  Customer ID: ", 1, 99999));
    if (index == -1) { printError("Customer not found!"); return; }
    cout << "  1. Name\n  2. Phone\n  3. City\n  4. Password\n";
    switch (readInt("  What do you want to change? ", 1, 4)) {
        case 1: customers[index].name = readText("  New name: "); break;
        case 2: customers[index].phone = readPhone(); break;
        case 3: customers[index].city = readText("  New city: "); break;
        case 4: customers[index].password = readText("  New password: "); break;
    }
    saveData();
    printSuccess("Customer updated successfully!");
}

void Bank::deleteCustomer() {
    printTitle("Delete Customer");
    int index = findCustomerIndex(readInt("  Customer ID: ", 1, 99999));
    if (index == -1) { printError("Customer not found!"); return; }
    printWarning("This will also delete all accounts of " + customers[index].name + ".");
    if (readInt("  Confirm? (1 = Yes, 2 = No): ", 1, 2) == 2) { printWarning("Cancelled."); return; }
    for (int i = accountCount - 1; i >= 0; i--)      // remove the customer's accounts first
        if (accounts[i].customerId == customers[index].id) removeAccountAt(i);
    for (int i = index; i < customerCount - 1; i++) customers[i] = customers[i + 1];
    customerCount--;
    saveData();
    printSuccess("Customer deleted successfully!");
}

void Bank::viewAllCustomers() const {
    printTitle("All Customers (" + to_string(customerCount) + ")");
    displayCustomerHeader();
    for (int i = 0; i < customerCount; i++) displayCustomer(customers[i]);
}

void Bank::showCustomersSortedByName() const {       // bubble sort on a copy
    Customer temp[MAX_CUSTOMERS];
    for (int i = 0; i < customerCount; i++) temp[i] = customers[i];
    for (int i = 0; i < customerCount - 1; i++)
        for (int j = 0; j < customerCount - i - 1; j++)
            if (temp[j].name > temp[j + 1].name) { Customer swap = temp[j]; temp[j] = temp[j + 1]; temp[j + 1] = swap; }
    printTitle("Customers Sorted by Name");
    displayCustomerHeader();
    for (int i = 0; i < customerCount; i++) displayCustomer(temp[i]);
}

// ================= Account management =================

void Bank::openAccount() {
    if (accountCount >= MAX_ACCOUNTS) { printError("Account list is full!"); return; }
    printTitle("Open New Account");
    int custId = readInt("  Customer ID: ", 1, 99999);
    if (findCustomerIndex(custId) == -1) { printError("Customer not found. Add the customer first."); return; }
    cout << "  1. Savings (minimum balance 500)\n  2. Current (minimum balance 0)\n  3. Fixed   (minimum balance 1000)\n";
    Account a;
    a.accNo = nextAccountNo();
    a.customerId = custId;
    a.type = (AccountType)readInt("  Account type: ", 1, 3);
    a.balance = readDouble("  Opening deposit: ", minBalance(a.type));
    accounts[accountCount++] = a;
    if (a.balance > 0) addTransaction(a.accNo, DEPOSIT, a.balance, a.balance);
    saveData();
    printSuccess("Account " + to_string(a.accNo) + " opened successfully!");
}

void Bank::searchAccount() const {
    printTitle("Search Account");
    int index = findAccountIndex(readInt("  Account number: ", 1, 999999));
    if (index == -1) { printError("Account not found!"); return; }
    displayAccountHeader();
    displayAccount(accounts[index], ownerName(accounts[index].customerId));
}

void Bank::closeAccount() {                          // pays out the remaining balance, then closes
    printTitle("Close Account");
    Account* a = getAccount(readInt("  Account number: ", 1, 999999));
    if (a == nullptr) { printError("Account not found!"); return; }
    if (a->status == CLOSED) { printWarning("This account is already closed."); return; }
    if (a->balance > 0) {
        printWarning("Paying out remaining balance: " + money(a->balance));
        addTransaction(a->accNo, WITHDRAW, a->balance, 0);
    }
    a->balance = 0;
    a->status = CLOSED;
    saveData();
    printSuccess("Account closed successfully!");
}

void Bank::deleteAccount() {                         // only closed accounts can be deleted
    printTitle("Delete Account");
    int index = findAccountIndex(readInt("  Account number: ", 1, 999999));
    if (index == -1) { printError("Account not found!"); return; }
    if (accounts[index].status != CLOSED) { printWarning("Close the account first, then delete it."); return; }
    removeAccountAt(index);
    saveData();
    printSuccess("Account deleted successfully!");
}

void Bank::viewAllAccounts() const {
    printTitle("All Accounts (" + to_string(accountCount) + ")");
    displayAccountHeader();
    for (int i = 0; i < accountCount; i++) displayAccount(accounts[i], ownerName(accounts[i].customerId));
}

void Bank::showAccountsSortedByBalance() const {     // insertion sort (highest first) on a copy
    Account temp[MAX_ACCOUNTS];
    for (int i = 0; i < accountCount; i++) temp[i] = accounts[i];
    for (int i = 1; i < accountCount; i++) {
        Account key = temp[i];
        int j = i - 1;
        while (j >= 0 && temp[j].balance < key.balance) { temp[j + 1] = temp[j]; j--; }
        temp[j + 1] = key;
    }
    printTitle("Accounts Sorted by Balance (High to Low)");
    displayAccountHeader();
    for (int i = 0; i < accountCount; i++) displayAccount(temp[i], ownerName(temp[i].customerId));
}

// ================= Money operations =================

void Bank::changeBalance(int accNo, bool isDeposit) {
    Account* a = getAccount(accNo);                  // pointer to the real account
    if (a == nullptr) { printError("Account not found!"); return; }
    double amount = readDouble(isDeposit ? "  Amount to deposit: " : "  Amount to withdraw: ", 0.01);
    if (!(isDeposit ? deposit(*a, amount) : withdraw(*a, amount))) {
        printError(isDeposit ? string("Deposit failed: the account is closed.")
                             : "Withdraw failed: account is closed or the minimum balance of " + money(minBalance(a->type)) + " would be broken.");
        return;
    }
    addTransaction(accNo, isDeposit ? DEPOSIT : WITHDRAW, amount, a->balance);
    saveData();
    printSuccess(string(isDeposit ? "Deposit" : "Withdraw") + " successful. New balance: " + money(a->balance));
}

void Bank::transferMoney(int fromAccNo) {
    Account* from = getAccount(fromAccNo);
    if (from == nullptr) { printError("Account not found!"); return; }
    Account* to = getAccount(readInt("  Destination account number: ", 1, 999999));
    if (to == nullptr) { printError("Destination account not found!"); return; }
    if (to == from) { printError("You cannot transfer to the same account!"); return; }
    if (to->status == CLOSED) { printError("The destination account is closed!"); return; }
    double amount = readDouble("  Amount to transfer: ", 0.01);
    if (!withdraw(*from, amount)) {
        printError("Transfer failed: account is closed or the minimum balance of " + money(minBalance(from->type)) + " would be broken.");
        return;
    }
    deposit(*to, amount);
    addTransaction(from->accNo, TRANSFER_OUT, amount, from->balance);
    addTransaction(to->accNo, TRANSFER_IN, amount, to->balance);
    saveData();
    printSuccess("Transfer successful. Your new balance: " + money(from->balance));
}

void Bank::showHistory(int accNo) const {
    if (findAccountIndex(accNo) == -1) { printError("Account not found!"); return; }
    printTitle("Transaction History of Account " + to_string(accNo));
    displayTransactionHeader();
    int count = 0;
    for (int i = 0; i < transCount; i++)
        if (transactions[i].accNo == accNo) { displayTransaction(transactions[i]); count++; }
    if (count == 0) printWarning("No transactions yet.");
}

void Bank::viewAllTransactions() const {
    printTitle("All Transactions (" + to_string(transCount) + ")");
    displayTransactionHeader();
    for (int i = 0; i < transCount; i++) displayTransaction(transactions[i]);
}

void Bank::showStatistics() const {
    double total = 0, highest = -1, totalIn = 0, totalOut = 0;
    int active = 0, richest = -1, typeCount[4] = {0, 0, 0, 0};   // typeCount[1..3] = Savings, Current, Fixed
    for (int i = 0; i < accountCount; i++) {
        total += accounts[i].balance;
        typeCount[accounts[i].type]++;
        if (accounts[i].status == ACTIVE) active++;
        if (accounts[i].balance > highest) { highest = accounts[i].balance; richest = i; }
    }
    for (int i = 0; i < transCount; i++) {
        if (transactions[i].type == DEPOSIT) totalIn += transactions[i].amount;
        if (transactions[i].type == WITHDRAW) totalOut += transactions[i].amount;
    }
    printTitle("BANK STATISTICS");
    statLine("Total customers", to_string(customerCount));
    statLine("Total accounts", to_string(accountCount) + " (" + to_string(active) + " active)");
    statLine("Savings/Current/Fixed", to_string(typeCount[1]) + " / " + to_string(typeCount[2]) + " / " + to_string(typeCount[3]));
    statLine("Money in the bank", money(total));
    if (active > 0) statLine("Average balance", money(total / active));
    if (richest != -1) statLine("Highest balance", money(highest) + " (Account " + to_string(accounts[richest].accNo) + ", " + ownerName(accounts[richest].customerId) + ")");
    statLine("Total deposited", money(totalIn));
    statLine("Total withdrawn", money(totalOut));
    statLine("Total transactions", to_string(transCount));
}

// ================= Login and customer self-service =================

bool Bank::adminLogin() const {
    string user = readText("  Admin username: ");
    return user == "admin" && readText("  Admin password: ") == "admin123";
}

int Bank::customerLogin() const {
    int id = readInt("  Customer ID: ", 1, 99999);
    string pass = readText("  Password: ");
    int index = findCustomerIndex(id);
    if (index == -1 || customers[index].password != pass) return -1;
    printSuccess("Welcome, " + customers[index].name + "!");
    return id;
}

int Bank::showCustomerAccounts(int custId) const {   // shows the accounts and returns how many
    int count = 0;
    for (int i = 0; i < accountCount; i++) {
        if (accounts[i].customerId != custId) continue;
        if (count++ == 0) displayAccountHeader();
        displayAccount(accounts[i], ownerName(custId));
    }
    if (count == 0) printWarning("This customer has no accounts.");
    return count;
}

bool Bank::ownsAccount(int accNo, int custId) const {
    int index = findAccountIndex(accNo);
    return index != -1 && accounts[index].customerId == custId;
}

int Bank::countAccounts(int custId) const {
    int count = 0;
    for (int i = 0; i < accountCount; i++) if (accounts[i].customerId == custId) count++;
    return count;
}

int Bank::firstAccountNo(int custId) const {
    for (int i = 0; i < accountCount; i++) if (accounts[i].customerId == custId) return accounts[i].accNo;
    return -1;
}

void Bank::showProfile(int custId) const {
    int index = findCustomerIndex(custId);
    if (index == -1) return;
    printTitle("My Profile");
    displayCustomerHeader();
    displayCustomer(customers[index]);
    printTitle("My Accounts");
    showCustomerAccounts(custId);
}

void Bank::changePassword(int custId) {
    int index = findCustomerIndex(custId);
    if (index == -1) return;
    if (readText("  Current password: ") != customers[index].password) { printError("Wrong password!"); return; }
    customers[index].password = readText("  New password: ");
    saveData();
    printSuccess("Password changed successfully!");
}
