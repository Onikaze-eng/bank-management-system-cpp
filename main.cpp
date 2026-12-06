#include "bank.h"
#include <iostream>
using namespace std;

int main() {
    int choice;
    do {
        cout << "\n========== BANK MANAGEMENT SYSTEM ==========" << endl;
        cout << "1. Create New Account" << endl;
        cout << "2. Search Account" << endl;
        cout << "3. Deposit Money" << endl;
        cout << "4. Withdraw Money" << endl;
        cout << "5. Transfer Funds" << endl;
        cout << "6. Display All Accounts" << endl;
        cout << "7. View Transaction History" << endl;
        cout << "8. Close Account" << endl;
        cout << "9. Exit" << endl;
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1: createAccount(); break;
            case 2: searchAccount(); break;
            case 3: depositMoney(); break;
            case 4: withdrawMoney(); break;
            case 5: transferFunds(); break;
            case 6: displayAllAccounts(); break;
            case 7: viewTransactionHistory(); break;
            case 8: closeAccount(); break;
            case 9: cout << "Thank you for using Bank Management System." << endl; break;
            default: cout << "Invalid choice. Please try again." << endl;
        }
    } while (choice != 9);
    return 0;
}
