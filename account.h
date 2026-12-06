#ifndef ACCOUNT_H
#define ACCOUNT_H

struct Account {
    int accNo;
    char holderName[40];
    char accountType[15]; // Savings or Current
    double balance;
    bool active;
};

struct Transaction {
    int accNo;
    char type[15];        // Deposit, Withdraw, Transfer-In, Transfer-Out
    double amount;
    double balanceAfter;
};

#endif // ACCOUNT_H
