#include "bank.h"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <cstring>
#include <string>
#include <limits>
using namespace std;

static void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

bool accountExists(int accNo) {
    ifstream in(ACCOUNT_FILE, ios::binary);
    if (!in) return false;
    Account acc;
    while (in.read(reinterpret_cast<char *>(&acc), sizeof(acc))) {
        if (acc.active && acc.accNo == accNo) return true;
    }
    return false;
}

void logTransaction(int accNo, const char *type, double amount, double balanceAfter) {
    ofstream out(TXN_FILE, ios::binary | ios::app);
    if (!out) return;
    Transaction t{};
    t.accNo = accNo;
    strncpy(t.type, type, sizeof(t.type) - 1);
    t.amount = amount;
    t.balanceAfter = balanceAfter;
    out.write(reinterpret_cast<char *>(&t), sizeof(t));
}

void createAccount() {
    Account acc{};
    cout << "Enter Account Number : ";
    if (!(cin >> acc.accNo) || acc.accNo <= 0) {
        cout << "Invalid account number." << endl;
        clearInput();
        return;
    }
    if (accountExists(acc.accNo)) {
        cout << "Error: Account " << acc.accNo << " already exists." << endl;
        return;
    }

    clearInput();
    cout << "Enter Holder Name    : ";
    cin.getline(acc.holderName, sizeof(acc.holderName));

    int typeChoice;
    cout << "Account Type (1. Savings / 2. Current): ";
    cin >> typeChoice;
    strncpy(acc.accountType, (typeChoice == 2) ? "Current" : "Savings", sizeof(acc.accountType) - 1);

    cout << "Initial Deposit (INR): ";
    if (!(cin >> acc.balance) || acc.balance < 500.0) {
        cout << "Minimum initial deposit is 500.00." << endl;
        clearInput();
        return;
    }
    acc.active = true;

    ofstream out(ACCOUNT_FILE, ios::binary | ios::app);
    if (!out) {
        cerr << "Error: Unable to open account database." << endl;
        return;
    }
    out.write(reinterpret_cast<char *>(&acc), sizeof(acc));
    out.close();

    logTransaction(acc.accNo, "Opening", acc.balance, acc.balance);
    cout << "Account " << acc.accNo << " created successfully." << endl;
}

void searchAccount() {
    int target;
    cout << "Enter Account Number to search: ";
    cin >> target;

    ifstream in(ACCOUNT_FILE, ios::binary);
    if (!in) {
        cout << "No accounts found." << endl;
        return;
    }
    Account acc;
    while (in.read(reinterpret_cast<char *>(&acc), sizeof(acc))) {
        if (acc.active && acc.accNo == target) {
            cout << "\n--- Account Details ---" << endl;
            cout << "Account No   : " << acc.accNo << endl;
            cout << "Holder Name  : " << acc.holderName << endl;
            cout << "Account Type : " << acc.accountType << endl;
            cout << "Balance      : Rs. " << fixed << setprecision(2) << acc.balance << endl;
            return;
        }
    }
    cout << "Account " << target << " not found." << endl;
}

void depositMoney() {
    int target;
    double amount;
    cout << "Enter Account Number : ";
    cin >> target;
    cout << "Deposit Amount (INR) : ";
    cin >> amount;

    if (amount <= 0) {
        cout << "Deposit amount must be positive." << endl;
        return;
    }

    fstream file(ACCOUNT_FILE, ios::binary | ios::in | ios::out);
    if (!file) {
        cerr << "Error: Unable to open account database." << endl;
        return;
    }
    Account acc;
    while (file.read(reinterpret_cast<char *>(&acc), sizeof(acc))) {
        if (acc.active && acc.accNo == target) {
            acc.balance += amount;
            file.seekp(-static_cast<streamoff>(sizeof(acc)), ios::cur);
            file.write(reinterpret_cast<char *>(&acc), sizeof(acc));
            logTransaction(acc.accNo, "Deposit", amount, acc.balance);
            cout << "Deposited Rs. " << fixed << setprecision(2) << amount
                 << " | New Balance: Rs. " << acc.balance << endl;
            return;
        }
    }
    cout << "Account " << target << " not found." << endl;
}

void withdrawMoney() {
    int target;
    double amount;
    cout << "Enter Account Number  : ";
    cin >> target;
    cout << "Withdraw Amount (INR) : ";
    cin >> amount;

    if (amount <= 0) {
        cout << "Withdrawal amount must be positive." << endl;
        return;
    }

    fstream file(ACCOUNT_FILE, ios::binary | ios::in | ios::out);
    if (!file) {
        cerr << "Error: Unable to open account database." << endl;
        return;
    }
    Account acc;
    while (file.read(reinterpret_cast<char *>(&acc), sizeof(acc))) {
        if (acc.active && acc.accNo == target) {
            if (amount > acc.balance) {
                cout << "Insufficient balance. Available: Rs. "
                     << fixed << setprecision(2) << acc.balance << endl;
                return;
            }
            acc.balance -= amount;
            file.seekp(-static_cast<streamoff>(sizeof(acc)), ios::cur);
            file.write(reinterpret_cast<char *>(&acc), sizeof(acc));
            logTransaction(acc.accNo, "Withdraw", amount, acc.balance);
            cout << "Withdrew Rs. " << fixed << setprecision(2) << amount
                 << " | New Balance: Rs. " << acc.balance << endl;
            return;
        }
    }
    cout << "Account " << target << " not found." << endl;
}

void transferFunds() {
    int fromAcc, toAcc;
    double amount;
    cout << "From Account Number  : ";
    cin >> fromAcc;
    cout << "To Account Number    : ";
    cin >> toAcc;
    cout << "Transfer Amount (INR): ";
    cin >> amount;

    if (fromAcc == toAcc || amount <= 0) {
        cout << "Invalid transfer details." << endl;
        return;
    }

    fstream file(ACCOUNT_FILE, ios::binary | ios::in | ios::out);
    if (!file) {
        cerr << "Error: Unable to open account database." << endl;
        return;
    }

    Account src{}, dst{}, acc{};
    streampos srcPos = -1, dstPos = -1;
    while (file.read(reinterpret_cast<char *>(&acc), sizeof(acc))) {
        if (acc.active && acc.accNo == fromAcc) {
            src = acc;
            srcPos = file.tellg() - static_cast<streamoff>(sizeof(acc));
        } else if (acc.active && acc.accNo == toAcc) {
            dst = acc;
            dstPos = file.tellg() - static_cast<streamoff>(sizeof(acc));
        }
    }

    if (srcPos == -1 || dstPos == -1) {
        cout << "One or both accounts were not found." << endl;
        return;
    }
    if (amount > src.balance) {
        cout << "Insufficient balance in source account." << endl;
        return;
    }

    file.clear();
    src.balance -= amount;
    dst.balance += amount;

    file.seekp(srcPos);
    file.write(reinterpret_cast<char *>(&src), sizeof(src));
    file.seekp(dstPos);
    file.write(reinterpret_cast<char *>(&dst), sizeof(dst));

    logTransaction(src.accNo, "Transfer-Out", amount, src.balance);
    logTransaction(dst.accNo, "Transfer-In", amount, dst.balance);
    cout << "Transferred Rs. " << fixed << setprecision(2) << amount
         << " from " << fromAcc << " to " << toAcc << "." << endl;
}

void displayAllAccounts() {
    ifstream in(ACCOUNT_FILE, ios::binary);
    if (!in) {
        cout << "No account records available." << endl;
        return;
    }
    cout << "\n" << left << setw(10) << "Acc No"
         << setw(22) << "Holder Name"
         << setw(12) << "Type"
         << "Balance (INR)" << endl;
    cout << string(58, '-') << endl;

    Account acc;
    int count = 0;
    while (in.read(reinterpret_cast<char *>(&acc), sizeof(acc))) {
        if (acc.active) {
            cout << left << setw(10) << acc.accNo
                 << setw(22) << acc.holderName
                 << setw(12) << acc.accountType
                 << fixed << setprecision(2) << acc.balance << endl;
            count++;
        }
    }
    if (count == 0) cout << "No active accounts found." << endl;
    else cout << string(58, '-') << "\nTotal Active Accounts: " << count << endl;
}

void viewTransactionHistory() {
    int target;
    cout << "Enter Account Number for statement: ";
    cin >> target;

    ifstream in(TXN_FILE, ios::binary);
    if (!in) {
        cout << "No transaction history available." << endl;
        return;
    }
    cout << "\n" << left << setw(16) << "Type"
         << setw(14) << "Amount"
         << "Balance After" << endl;
    cout << string(44, '-') << endl;

    Transaction t;
    int count = 0;
    while (in.read(reinterpret_cast<char *>(&t), sizeof(t))) {
        if (t.accNo == target) {
            cout << left << setw(16) << t.type
                 << fixed << setprecision(2)
                 << setw(14) << t.amount
                 << t.balanceAfter << endl;
            count++;
        }
    }
    if (count == 0) cout << "No transactions found for account " << target << "." << endl;
}

void closeAccount() {
    int target;
    cout << "Enter Account Number to close: ";
    cin >> target;

    fstream file(ACCOUNT_FILE, ios::binary | ios::in | ios::out);
    if (!file) {
        cerr << "Error: Unable to open account database." << endl;
        return;
    }
    Account acc;
    while (file.read(reinterpret_cast<char *>(&acc), sizeof(acc))) {
        if (acc.active && acc.accNo == target) {
            acc.active = false;
            file.seekp(-static_cast<streamoff>(sizeof(acc)), ios::cur);
            file.write(reinterpret_cast<char *>(&acc), sizeof(acc));
            cout << "Account " << target << " closed successfully." << endl;
            return;
        }
    }
    cout << "Account " << target << " not found." << endl;
}
