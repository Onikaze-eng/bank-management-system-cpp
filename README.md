# Bank Management System (C++)

**Course:** Computer Programming Lab (15261106) – Experiment 16  
**Student:** Yogansh Singh Chauhan (Enrolment No.: BTCE26O1056)  
**Institution:** Madhav Institute of Technology & Science, Gwalior (M.P.), India

## Overview
A modular, menu-driven Bank Management System written in C++ demonstrating structures, multi-file modular programming, and persistent binary file handling (`accounts.dat` and `transactions.dat`).

## Features
- Create Savings or Current accounts with duplicate-ID and minimum-deposit validation
- Search account details by account number
- Deposit and withdraw funds with overdraft protection
- Transfer funds between active accounts
- Display all active accounts in a formatted table
- View per-account transaction history statements
- Close accounts safely

## Project Structure
- `account.h` – `Account` and `Transaction` data structures
- `bank.h` – Banking module function declarations and file constants
- `bank.cpp` – Binary file persistence and banking operations implementation
- `main.cpp` – Menu-driven user interface

## Build & Run
```bash
g++ -std=c++17 main.cpp bank.cpp -o bank_app
./bank_app
```
