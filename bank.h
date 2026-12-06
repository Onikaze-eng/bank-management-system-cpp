#ifndef BANK_H
#define BANK_H

#include "account.h"

const char *const ACCOUNT_FILE = "accounts.dat";
const char *const TXN_FILE     = "transactions.dat";

bool accountExists(int accNo);
void logTransaction(int accNo, const char *type, double amount, double balanceAfter);
void createAccount();
void searchAccount();
void depositMoney();
void withdrawMoney();
void transferFunds();
void displayAllAccounts();
void viewTransactionHistory();
void closeAccount();

#endif // BANK_H
