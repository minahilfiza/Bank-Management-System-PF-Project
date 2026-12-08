==========================================================
  BANK MANAGEMENT SYSTEM  -  C++ Programming Fundamentals
==========================================================

FOLDER STRUCTURE
  BankManagementSystem/
      main.cpp            Program start, colored menus (main, admin, customer), logins
      Customer.h/.cpp     Customer struct, color helpers, input validation, file helper
      Account.h/.cpp      Account struct, enums, deposit/withdraw, account display
      Transaction.h/.cpp  Transaction struct, live date/time, history display
      Bank.h/.cpp         Bank class: all operations, search, sort, statistics, files
      Data/               customers.txt, accounts.txt, transactions.txt
      README.txt          This file

HOW TO COMPILE (g++)
      g++ main.cpp Customer.cpp Account.cpp Transaction.cpp Bank.cpp -o bank
  Visual Studio: add all .cpp and .h files to an empty C++ project, then press Ctrl+F5.

HOW TO RUN
  Windows: bank.exe     Linux/Mac: ./bank
  The program creates the Data folder and sample data (20 customers,
  30 accounts) by itself on the first run.

LOGIN DETAILS
  Admin     : username  admin      password  admin123
  Customers : ID 101 to 120        password  pass + ID   (example: 101 / pass101)

LIVE INFORMATION
  Every menu shows the live date and time. The main and admin menus also show
  live bank totals (customers, accounts, money in bank). The customer menu shows
  the customer's name and live total balance - they update after every change.

COLORS
  Green [OK] success   Red [X] error   Yellow [!] warning   Cyan titles and tables
  Pink = questions. Closed accounts and money going out are red, money coming in is green.

FEATURES
  Admin     : add / search / update / delete customers, sorted customer list,
              open / search / close / delete accounts, sorted account list,
              deposit, withdraw, transfer, history, all transactions, statistics
  Customer  : profile and accounts, deposit, withdraw, transfer, history, change password

RULES
  - Minimum balance: Savings 500, Current 0, Fixed 1000
  - Customer IDs are automatic (101, 102, ...). Phone numbers: exactly 11 digits
  - A customer with ONE account never has to choose it
  - An account must be closed before it can be deleted
  - Deleting a customer also deletes that customer's accounts
  - Every change is saved to the Data files immediately

SYLLABUS CONCEPTS (where to find them)
  if / else / nested if / switch : every file (switch: menus in main.cpp, updateCustomer)
  Loops                          : do-while menus (main.cpp), while/for loops everywhere,
                                   input validation loops (Customer.cpp)
  Functions                      : menu-driven design, parameters, return values,
                                   reference parameters (deposit/withdraw in Account.cpp)
  Arrays / structures            : customers[], accounts[] (Bank.h); Customer, Account, Transaction
  File handling                  : saveData / loadData in Bank.cpp (text files, '|' separated)
  Searching                      : linear (customers), binary (accounts) in Bank.cpp
  Sorting                        : bubble sort (customers), insertion sort (accounts)
  Pointers + dynamic memory      : Transaction* with new / delete[] and Account* getAccount()
  STL vector                     : search results and splitLine()
  Function overloading           : displayAccount() in Account.cpp
  Enumerated types               : AccountType, AccountStatus, TransType
