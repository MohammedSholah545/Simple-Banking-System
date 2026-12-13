#include <iostream>
#include <string>
#include <iomanip>
#include <limits>

using namespace std;

const int MAX_ACCOUNTS = 100;

void clearInputStream() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}


int findAccountById(const int ids[], int count, int targetId) {
    for (int i = 0; i < count; i++) {
        if (ids[i] == targetId) {
            return i;
        }
    }
    return -1;
}

bool createAccount(int ids[], string names[], double balances[], int& count) {
    if (count >= MAX_ACCOUNTS) {
        cout << "[!] Bank storage is full. Cannot create more accounts.\n";
        return false;
    }

    int newId;
    string newName;
    double initialBalance;

    cout << "Enter Account ID: ";
    if (!(cin >> newId)) {
        clearInputStream();
        cout << "[!] Invalid ID input.\n";
        return false;
    }

    if (findAccountById(ids, count, newId) != -1) {
        cout << "[!] Account ID already exists.\n";
        return false;
    }

    clearInputStream();
    cout << "Enter Customer Name: ";
    getline(cin, newName);
    if (newName.empty()) {
        cout << "[!] Name cannot be empty.\n";
        return false;
    }

    cout << "Enter Initial Balance: ";
    if (!(cin >> initialBalance) || initialBalance < 0) {
        clearInputStream();
        cout << "[!] Initial balance must be a non-negative number.\n";
        return false;
    }

    ids[count] = newId;
    names[count] = newName;
    balances[count] = initialBalance;
    count++;

    cout << "[+] Account created successfully!\n";
    return true;
}

bool deposit(double balances[], int index, double amount) {
    if (index < 0 || amount <= 0) {
        return false;
    }
    balances[index] += amount;
    return true;
}

bool withdraw(double balances[], int index, double amount) {
    if (index < 0 || amount <= 0 || amount > balances[index]) {
        return false;
    }
    balances[index] -= amount;
    return true;
}

void checkBalance(const int ids[], const string names[], const double balances[], int count) {
    int targetId;
    cout << "Enter Account ID to check balance: ";
    if (!(cin >> targetId)) {
        clearInputStream();
        cout << "[!] Invalid ID input.\n";
        return;
    }

    int idx = findAccountById(ids, count, targetId);
    if (idx == -1) {
        cout << "[!] Account not found.\n";
        return;
    }

    cout << fixed << setprecision(2);
    cout << "Account ID: " << ids[idx]
        << " | Name: " << names[idx]
        << " | Balance: " << balances[idx] << "\n";
}


void listAccounts(const int ids[], const string names[], const double balances[], int count) {
    if (count == 0) {
        cout << "[!] No accounts in the system yet.\n";
        return;
    }

    cout << "\n==========================================================\n";
    cout << left << setw(10) << "ID"
        << left << setw(25) << "Customer Name"
        << right << setw(15) << "Balance" << "\n";
    cout << "==========================================================\n";

    cout << fixed << setprecision(2);
    for (int i = 0; i < count; i++) {
        cout << left << setw(10) << ids[i]
            << left << setw(25) << names[i]
            << right << setw(15) << balances[i] << "\n";
    }
    cout << "==========================================================\n";
}

void printMenu() {
    cout << "\n--- Simple Banking System ---\n";
    cout << "1. Create Account\n";
    cout << "2. Deposit\n";
    cout << "3. Withdraw\n";
    cout << "4. Check Balance\n";
    cout << "5. List Accounts\n";
    cout << "6. Exit\n";
    cout << "Choose an option: ";
}

int main() {
    int ids[MAX_ACCOUNTS];
    string names[MAX_ACCOUNTS];
    double balances[MAX_ACCOUNTS];
    int accountCount = 0;

    int choice;
    bool running = true;

    while (running) {
        printMenu();

        if (!(cin >> choice)) {
            clearInputStream();
            cout << "[!] Please enter a valid number from the menu.\n";
            continue;
        }

        switch (choice) {
        case 1:
            createAccount(ids, names, balances, accountCount);
            break;

        case 2: {
            int id;
            double amount;
            cout << "Enter Account ID: ";
            if (!(cin >> id)) {
                clearInputStream();
                cout << "[!] Invalid ID input.\n";
                break;
            }

            int idx = findAccountById(ids, accountCount, id);
            if (idx == -1) {
                cout << "[!] Account not found.\n";
                break;
            }

            cout << "Enter Deposit Amount: ";
            if (!(cin >> amount)) {
                clearInputStream();
                cout << "[!] Invalid amount input.\n";
                break;
            }

            if (deposit(balances, idx, amount)) {
                cout << fixed << setprecision(2);
                cout << "[+] Deposit successful! New Balance: " << balances[idx] << "\n";
            }
            else {
                cout << "[!] Deposit failed. Amount must be greater than 0.\n";
            }
            break;
        }

        case 3: {
            int id;
            double amount;
            cout << "Enter Account ID: ";
            if (!(cin >> id)) {
                clearInputStream();
                cout << "[!] Invalid ID input.\n";
                break;
            }

            int idx = findAccountById(ids, accountCount, id);
            if (idx == -1) {
                cout << "[!] Account not found.\n";
                break;
            }

            cout << "Enter Withdraw Amount: ";
            if (!(cin >> amount)) {
                clearInputStream();
                cout << "[!] Invalid amount input.\n";
                break;
            }

            if (withdraw(balances, idx, amount)) {
                cout << fixed << setprecision(2);
                cout << "[+] Withdrawal successful! New Balance: " << balances[idx] << "\n";
            }
            else {
                cout << "[!] Withdrawal failed. Check amount or available balance.\n";
            }
            break;
        }

        case 4:
            checkBalance(ids, names, balances, accountCount);
            break;

        case 5:
            listAccounts(ids, names, balances, accountCount);
            break;

        case 6:
            running = false;
            cout << "Exiting program. Goodbye!\n";
            break;

        default:
            cout << "[!] Invalid choice. Please select between 1 and 6.\n";
            break;
        }
    }

    return 0;
}