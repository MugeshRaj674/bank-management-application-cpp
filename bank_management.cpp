#include <cctype>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

class BankAccount {
private:
    string accountNumber;
    string holderName;
    string pinHash;
    double balance;

public:
    BankAccount() : balance(0.0) {}

    BankAccount(const string& accNo, const string& name,
                const string& hashedPin, double initialBalance)
        : accountNumber(accNo),
          holderName(name),
          pinHash(hashedPin),
          balance(initialBalance) {}

    static string hashPin(const string& pin) {
        uint64_t hash = 14695981039346656037ULL;
        for (unsigned char c : pin) {
            hash ^= c;
            hash *= 1099511628211ULL;
        }
        ostringstream oss;
        oss << hex << hash;
        return oss.str();
    }

    string getAccountNumber() const { return accountNumber; }
    string getHolderName() const { return holderName; }
    double getBalance() const { return balance; }

    bool verifyPin(const string& pin) const {
        return hashPin(pin) == pinHash;
    }

    bool deposit(double amount) {
        if (amount <= 0) {
            cout << "Deposit amount must be greater than zero.\n";
            return false;
        }
        balance += amount;
        return true;
    }

    bool withdraw(double amount) {
        if (amount <= 0) {
            cout << "Withdrawal amount must be greater than zero.\n";
            return false;
        }
        if (amount > balance) {
            cout << "Insufficient funds. Available balance: $"
                 << fixed << setprecision(2) << balance << "\n";
            return false;
        }
        balance -= amount;
        return true;
    }

    void displayDetails() const {
        cout << "  Account No. : " << accountNumber << "\n"
             << "  Account Name: " << holderName << "\n"
             << "  Balance     : $" << fixed << setprecision(2) << balance << "\n";
    }

    string serialize() const {
        ostringstream oss;
        oss << accountNumber << "|" << holderName << "|" << pinHash << "|"
            << fixed << setprecision(2) << balance;
        return oss.str();
    }

    static bool deserialize(const string& line, BankAccount& acc) {
        if (line.empty()) return false;
        stringstream ss(line);
        string accNo, name, hashedPin, balStr;

        if (!getline(ss, accNo, '|') ||
            !getline(ss, name, '|') ||
            !getline(ss, hashedPin, '|') ||
            !getline(ss, balStr)) {
            return false;
        }

        try {
            double bal = stod(balStr);
            acc = BankAccount(accNo, name, hashedPin, bal);
            return true;
        } catch (...) {
            return false;
        }
    }
};

class BankSystem {
private:
    vector<BankAccount> accounts;
    string dataFile;

    static bool isValidPin(const string& pin) {
        if (pin.length() != 4) return false;
        for (unsigned char c : pin) {
            if (!isdigit(c)) return false;
        }
        return true;
    }

    static bool readAmount(const string& prompt, double& amount) {
        cout << prompt;
        if (!(cin >> amount)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid amount. Please enter a numeric value.\n";
            return false;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return true;
    }

    void loadFromFile() {
        accounts.clear();
        ifstream file(dataFile);
        if (!file) return;

        string line;
        BankAccount acc;
        while (getline(file, line)) {
            if (BankAccount::deserialize(line, acc)) {
                accounts.push_back(acc);
            }
        }
    }

    bool saveToFile() const {
        ofstream file(dataFile, ios::trunc);
        if (!file) {
            cout << "Error: Could not save records to file.\n";
            return false;
        }
        for (const auto& acc : accounts) {
            file << acc.serialize() << "\n";
        }
        return true;
    }

    int findAccountIndex(const string& accNo) const {
        for (size_t i = 0; i < accounts.size(); ++i) {
            if (accounts[i].getAccountNumber() == accNo) {
                return static_cast<int>(i);
            }
        }
        return -1;
    }

    int authenticateAccount() const {
        string accNo, pin;
        cout << "Enter Account Number : ";
        getline(cin, accNo);

        int idx = findAccountIndex(accNo);
        if (idx == -1) {
            cout << "Account not found.\n";
            return -1;
        }

        cout << "Enter 4-digit PIN    : ";
        getline(cin, pin);

        if (!accounts[idx].verifyPin(pin)) {
            cout << "Incorrect PIN. Access denied.\n";
            return -1;
        }
        return idx;
    }

public:
    explicit BankSystem(const string& filename = "bankRecords.txt")
        : dataFile(filename) {
        loadFromFile();
    }

    void createAccount() {
        string accNo, name, pin;
        double initialDeposit = 0.0;

        cout << "\n----------- Create New Account -----------\n";
        cout << "Enter Account Number : ";
        getline(cin, accNo);

        if (accNo.empty() || accNo.find('|') != string::npos) {
            cout << "Invalid account number.\n";
            return;
        }
        if (findAccountIndex(accNo) != -1) {
            cout << "An account with this number already exists.\n";
            return;
        }

        cout << "Enter Account Holder : ";
        getline(cin, name);
        if (name.empty() || name.find('|') != string::npos) {
            cout << "Invalid holder name.\n";
            return;
        }

        cout << "Set 4-digit PIN      : ";
        getline(cin, pin);
        if (!isValidPin(pin)) {
            cout << "PIN must be exactly 4 digits.\n";
            return;
        }

        if (!readAmount("Enter Initial Deposit: $", initialDeposit) ||
            initialDeposit < 0) {
            cout << "Initial deposit cannot be negative.\n";
            return;
        }

        accounts.emplace_back(accNo, name, BankAccount::hashPin(pin), initialDeposit);
        if (saveToFile()) {
            cout << "\nAccount created and saved successfully!\n";
        }
    }

    void depositMoney() {
        cout << "\n------------- Deposit Money -------------\n";
        int idx = authenticateAccount();
        if (idx == -1) return;

        double amount = 0.0;
        if (!readAmount("Enter Deposit Amount : $", amount)) return;

        if (accounts[idx].deposit(amount) && saveToFile()) {
            cout << "\nDeposit successful! New Balance: $"
                 << fixed << setprecision(2) << accounts[idx].getBalance() << "\n";
        }
    }

    void withdrawMoney() {
        cout << "\n------------- Withdraw Money -------------\n";
        int idx = authenticateAccount();
        if (idx == -1) return;

        double amount = 0.0;
        if (!readAmount("Enter Withdraw Amount: $", amount)) return;

        if (accounts[idx].withdraw(amount) && saveToFile()) {
            cout << "\nWithdrawal successful! New Balance: $"
                 << fixed << setprecision(2) << accounts[idx].getBalance() << "\n";
        }
    }

    void checkBalance() const {
        cout << "\n------------- Balance Inquiry -------------\n";
        int idx = authenticateAccount();
        if (idx == -1) return;

        cout << "\nAccount Summary:\n";
        cout << "-------------------------------------------\n";
        accounts[idx].displayDetails();
    }

    void displayAllAccounts() const {
        cout << "\n----------- Registered Accounts -----------\n";
        if (accounts.empty()) {
            cout << "No bank accounts found.\n";
            return;
        }

        cout << left << setw(15) << "Account No."
             << setw(22) << "Holder Name"
             << right << setw(12) << "Balance" << "\n";
        cout << "-------------------------------------------------\n";

        for (const auto& acc : accounts) {
            cout << left << setw(15) << acc.getAccountNumber()
                 << setw(22) << acc.getHolderName()
                 << right << "$" << setw(11) << fixed << setprecision(2)
                 << acc.getBalance() << "\n";
        }
        cout << "-------------------------------------------------\n";
        cout << "Total Accounts: " << accounts.size() << "\n";
    }

    void closeAccount() {
        cout << "\n------------- Close Account -------------\n";
        int idx = authenticateAccount();
        if (idx == -1) return;

        string confirm;
        cout << "Confirm account closure? (Y/N): ";
        getline(cin, confirm);

        if (!confirm.empty() && (confirm[0] == 'y' || confirm[0] == 'Y')) {
            accounts.erase(accounts.begin() + idx);
            if (saveToFile()) {
                cout << "\nAccount closed and removed from records.\n";
            }
        } else {
            cout << "Account closure cancelled.\n";
        }
    }

    void menu() {
        int choice = 0;

        while (true) {
            cout << "\n=========================================\n";
            cout << "        BANK MANAGEMENT SYSTEM           \n";
            cout << "=========================================\n";
            cout << "  1. Create New Account\n";
            cout << "  2. Deposit Money\n";
            cout << "  3. Withdraw Money\n";
            cout << "  4. Check Balance\n";
            cout << "  5. Display All Accounts\n";
            cout << "  6. Close Account\n";
            cout << "  7. Exit\n";
            cout << "-----------------------------------------\n";
            cout << "Enter Your Choice (1-7): ";

            if (!(cin >> choice)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "\nInvalid input. Please enter a number from 1 to 7.\n";
                continue;
            }
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            switch (choice) {
                case 1:
                    createAccount();
                    break;
                case 2:
                    depositMoney();
                    break;
                case 3:
                    withdrawMoney();
                    break;
                case 4:
                    checkBalance();
                    break;
                case 5:
                    displayAllAccounts();
                    break;
                case 6:
                    closeAccount();
                    break;
                case 7:
                    cout << "\nExiting Bank Management System. Goodbye!\n";
                    return;
                default:
                    cout << "\nInvalid choice. Please try again.\n";
            }
        }
    }
};

int main() {
    BankSystem bank;
    bank.menu();
    return 0;
}
