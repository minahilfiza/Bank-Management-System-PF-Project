// Customer.h - Customer structure, color helpers and input helpers (shared by all files)
#ifndef CUSTOMER_H
#define CUSTOMER_H

#include <string>
#include <vector>
using namespace std;

struct Customer {
    int id = 0;
    string name, phone, city, password;
};

// ----- Colors and pretty printing -----
enum Color { COL_RESET, COL_RED, COL_GREEN, COL_YELLOW, COL_CYAN, COL_PINK };
void setColor(Color c);                           // change the text color
void printColored(Color c, const string& text);   // one colored line
void printTitle(const string& text);              // cyan title bar
void printSuccess(const string& text);            // green  [OK]
void printError(const string& text);              // red    [X]
void printWarning(const string& text);            // yellow [!]
string money(double value);                       // 1500 -> "1500.00"

// ----- Input helpers (each one repeats until the input is valid) -----
int readInt(const string& prompt, int minV, int maxV);
double readDouble(const string& prompt, double minV);
string readText(const string& prompt);            // not empty, no '|'
string readPhone();                               // exactly 11 digits

// ----- Customer and file helpers -----
vector<string> splitLine(const string& line, int n);   // split a file line at '|' into exactly n parts
Customer inputCustomer(int id);
void displayCustomerHeader();
void displayCustomer(const Customer& c);
string customerToLine(const Customer& c);
Customer customerFromLine(const string& line);

#endif
