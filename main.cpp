// main.cpp - Program entry point: creates the Bank, loads data and shows the menus
#include <iostream>
#include <iomanip>
#include "Bank.h"
using namespace std;

// Draws a colored menu with LIVE date/time and an info line, then returns the user's choice.
// Items starting with '-' are section headings. The list must end with "".
static int showMenu(const string& title, const string& info, const string items[], const string& zeroText) {
    printTitle(title);
    printColored(COL_GREEN, " " + currentDate() + "  |  " + info);
    int count = 0;
    for (int i = 0; !items[i].empty(); i++) {
        if (items[i][0] == '-') { printColored(COL_YELLOW, " " + items[i]); continue; }
        setColor(COL_CYAN);
        cout << " " << ++count << ". ";
        setColor(COL_RESET);
        cout << items[i] << "\n";
    }
    setColor(COL_CYAN);
    cout << " 0. ";
    setColor(COL_RESET);
    cout << zeroText << "\n";
    return readInt("Enter your choice: ", 0, count);
}

// One account  -> chosen automatically. Two or more -> the customer picks one. Returns -1 if none.
int askOwnAccount(const Bank& bank, int custId) {
    int total = bank.countAccounts(custId);
    if (total == 0) { printError("You do not have any account."); return -1; }
    if (total == 1) {
        printColored(COL_YELLOW, "Using your account number " + to_string(bank.firstAccountNo(custId)) + ".");
        return bank.firstAccountNo(custId);
    }
    bank.showCustomerAccounts(custId);
    int accNo = readInt("  Enter the account number to use: ", 1, 999999);
    if (!bank.ownsAccount(accNo, custId)) { printError("That account does not belong to you!"); return -1; }
    return accNo;
}

void customerMenu(Bank& bank, int custId) {
    static const string items[] = {"View my profile and accounts", "Deposit money", "Withdraw money", "Transfer money",
                                   "View transaction history", "Change password", ""};
    int choice = 0;
    do {
        choice = showMenu("CUSTOMER MENU", bank.ownerName(custId) + "  |  Total balance: " + money(bank.totalBalance(custId)), items, "Logout");
        int acc = (choice >= 2 && choice <= 5) ? askOwnAccount(bank, custId) : -1;   // choices 2 to 5 need an account
        switch (choice) {
            case 1: bank.showProfile(custId); break;
            case 2: if (acc != -1) bank.depositMoney(acc); break;
            case 3: if (acc != -1) bank.withdrawMoney(acc); break;
            case 4: if (acc != -1) bank.transferMoney(acc); break;
            case 5: if (acc != -1) bank.showHistory(acc); break;
            case 6: bank.changePassword(custId); break;
            case 0: printWarning("Logged out."); break;
        }
    } while (choice != 0);
}

void adminMenu(Bank& bank) {
    static const string items[] = {"--- Customers ---", "Add customer", "Search customer", "Update customer", "Delete customer",
        "View all customers", "View customers sorted by name", "--- Accounts ---", "Open account", "Search account",
        "Close account", "Delete account", "View all accounts", "View accounts sorted by balance", "--- Transactions ---",
        "Deposit money", "Withdraw money", "Transfer money", "View account history", "View all transactions", "Bank statistics", ""};
    int choice = 0;
    do {
        choice = showMenu("ADMIN MENU", bank.summary(), items, "Logout");
        switch (choice) {
            case 1:  bank.addCustomer(); break;
            case 2:  bank.searchCustomer(); break;
            case 3:  bank.updateCustomer(); break;
            case 4:  bank.deleteCustomer(); break;
            case 5:  bank.viewAllCustomers(); break;
            case 6:  bank.showCustomersSortedByName(); break;
            case 7:  bank.openAccount(); break;
            case 8:  bank.searchAccount(); break;
            case 9:  bank.closeAccount(); break;
            case 10: bank.deleteAccount(); break;
            case 11: bank.viewAllAccounts(); break;
            case 12: bank.showAccountsSortedByBalance(); break;
            case 13: bank.depositMoney(readInt("  Account number: ", 1, 999999)); break;
            case 14: bank.withdrawMoney(readInt("  Account number: ", 1, 999999)); break;
            case 15: bank.transferMoney(readInt("  From account number: ", 1, 999999)); break;
            case 16: bank.showHistory(readInt("  Account number: ", 1, 999999)); break;
            case 17: bank.viewAllTransactions(); break;
            case 18: bank.showStatistics(); break;
            case 0:  printWarning("Admin logged out."); break;
        }
    } while (choice != 0);
}

// Each login gives 3 tries
void doAdminLogin(Bank& bank) {
    for (int tries = 1; tries <= 3; tries++) {
        if (bank.adminLogin()) { adminMenu(bank); return; }
        printError("Wrong username or password (" + to_string(tries) + "/3).");
    }
}

void doCustomerLogin(Bank& bank) {
    for (int tries = 1; tries <= 3; tries++) {
        int custId = bank.customerLogin();
        if (custId != -1) { customerMenu(bank, custId); return; }
        printError("Wrong ID or password (" + to_string(tries) + "/3).");
    }
}

int main() {
    cout << fixed << setprecision(2);                 // money is shown with 2 decimals
    Bank bank;
    bank.loadData();
    static const string items[] = {"Admin login", "Customer login", ""};
    int choice = 0;
    do {
        choice = showMenu("BANK MANAGEMENT SYSTEM", bank.summary(), items, "Save and exit");
        switch (choice) {
            case 1: doAdminLogin(bank); break;
            case 2: doCustomerLogin(bank); break;
            case 0: bank.saveData(); printSuccess("Data saved. Goodbye!"); break;
        }
    } while (choice != 0);
    return 0;
}
