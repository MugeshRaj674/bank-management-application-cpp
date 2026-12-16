# Bank Management Application (C++)

A console-based Bank Management Application built in C++ using Object-Oriented Programming (OOP) and persistent file handling (`fstream`) to simulate core banking operations securely.

## Features
- **Create Account:** Register new customer accounts with a unique Account Number, Holder Name, hashed 4-digit PIN, and initial deposit.
- **Deposit Money:** Authenticate with Account Number and PIN to add funds and update stored records.
- **Withdraw Money:** Authenticate and withdraw funds with insufficient-balance validation.
- **Balance Inquiry:** Securely view account details and current balance.
- **Display All Accounts:** View a formatted summary of all registered accounts without exposing PINs.
- **Close Account:** Permanently remove an account after PIN verification and confirmation.
- **Persistent Storage:** Automatically saves and loads customer data using `bankRecords.txt`.

## OOP & Security Highlights
- **Encapsulation:** `BankAccount` encapsulates private customer data and exposes controlled methods for transactions and serialization.
- **Separation of Concerns:** `BankSystem` manages file I/O, authentication, and menu operations.
- **Hashed PIN Storage:** Customer PINs are hashed before writing to `bankRecords.txt` rather than saved in plain text.

## How to Compile and Run
```bash
g++ -std=c++17 bank_management.cpp -o bank_management
./bank_management
```
