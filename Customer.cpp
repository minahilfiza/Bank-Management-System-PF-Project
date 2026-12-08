// Customer.cpp - color helpers, input validation and customer functions
#include "Customer.h"
#include <iostream>
#include <iomanip>
#include <sstream>
#include <cstdlib>
#include <cmath>
#ifdef _WIN32
#include <windows.h>         // for console colors
#endif
using namespace std;

// ================= Colors (Windows uses the console API, Linux/Mac use ANSI codes) =================

void setColor(Color c) {
    cout << flush;                                   // show waiting text before the color changes
#ifdef _WIN32
    const int codes[6] = {7, 12, 10, 14, 11, 13};    // reset, red, green, yellow, cyan, pink
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), codes[c]);
#else
    const char* codes[6] = {"\033[0m", "\033[91m", "\033[92m", "\033[93m", "\033[96m", "\033[95m"};
    cout << codes[c];
#endif
}

void printColored(Color c, const string& text) { setColor(c); cout << text << "\n"; setColor(COL_RESET); }
void printTitle(const string& text)   { printColored(COL_CYAN, "\n========== " + text + " =========="); }
void printSuccess(const string& text) { printColored(COL_GREEN, "[OK] " + text); }
void printError(const string& text)   { printColored(COL_RED, "[X] " + text); }
void printWarning(const string& text) { printColored(COL_YELLOW, "[!] " + text); }

string money(double value) {
    stringstream ss;
    ss << fixed << setprecision(2) << value;
    return ss.str();
}

// ================= Input helpers =================

// Questions are pink, but what the user types stays normal
static void printPrompt(const string& text) { setColor(COL_PINK); cout << text; setColor(COL_RESET); }

// Reads a number from minV to maxV. Loops until valid. whole = true means no decimals allowed.
static double readNumber(const string& prompt, double minV, double maxV, bool whole) {
    string line, extra;
    while (true) {
        printPrompt(prompt);
        if (!getline(cin, line)) exit(0);            // input ended, stop the program
        stringstream ss(line);
        double value = 0;
        bool parsed = (ss >> value) && !(ss >> extra);   // a number and nothing after it
        if (!parsed || (whole && value != floor(value)))
            printError(whole ? "Please enter a valid whole number." : "Please enter a valid number.");
        else if (!(value >= minV && value <= maxV))
            printError("Enter a value from " + (whole ? to_string((int)minV) : money(minV)) + " to " + (whole ? to_string((int)maxV) : money(maxV)) + ".");
        else
            return value;
    }
}

int readInt(const string& prompt, int minV, int maxV) { return (int)readNumber(prompt, minV, maxV, true); }
double readDouble(const string& prompt, double minV)  { return readNumber(prompt, minV, 100000000, false); }

// Reads text that is not empty. The '|' sign is not allowed because files use it as a separator.
string readText(const string& prompt) {
    string line;
    while (true) {
        printPrompt(prompt);
        if (!getline(cin, line)) exit(0);
        if (line.find_first_not_of(' ') == string::npos) printError("Input cannot be empty.");
        else if (line.find('|') != string::npos) printError("The '|' character is not allowed.");
        else return line;
    }
}

// Phone number: exactly 11 digits, no letters, no spaces, no symbols
string readPhone() {
    while (true) {
        string p = readText("  Phone number (11 digits): ");
        if (p.find_first_not_of("0123456789") != string::npos) printError("Phone number must contain digits only (no letters or symbols).");
        else if (p.size() != 11) printError("Phone number must be exactly 11 digits (you typed " + to_string(p.size()) + ").");
        else return p;
    }
}

// ================= Customer functions =================

Customer inputCustomer(int id) {
    Customer c;
    c.id = id;
    c.name = readText("  Name: ");
    c.phone = readPhone();
    c.city = readText("  City: ");
    c.password = readText("  Password: ");
    return c;
}

void displayCustomerHeader() {
    setColor(COL_CYAN);
    cout << left << setw(8) << "ID" << setw(22) << "Name" << setw(16) << "Phone" << "City\n" << string(62, '-') << "\n";
    setColor(COL_RESET);
}

void displayCustomer(const Customer& c) {
    cout << left << setw(8) << c.id << setw(22) << c.name << setw(16) << c.phone << c.city << "\n";
}

// ================= File helpers: one record = one text line, parts separated by '|' =================

vector<string> splitLine(const string& line, int n) {
    vector<string> parts;
    stringstream ss(line);
    string part;
    while ((int)parts.size() < n) { getline(ss, part, '|'); parts.push_back(part); }   // missing parts become ""
    return parts;
}

string customerToLine(const Customer& c) {
    return to_string(c.id) + "|" + c.name + "|" + c.phone + "|" + c.city + "|" + c.password;
}

Customer customerFromLine(const string& line) {
    vector<string> p = splitLine(line, 5);
    Customer c;
    c.id = atoi(p[0].c_str());
    c.name = p[1];
    c.phone = p[2];
    c.city = p[3];
    c.password = p[4];
    return c;
}
