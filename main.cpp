#include <iostream>
#include <iomanip>
#include <string>
#include <limits>
using namespace std;

const int MAX_ACC = 50;
const int MAX_TX = 20;
const double MIN_BALANCE = 500.0;
const double INTEREST_RATE = 0.02;

int accNumber[MAX_ACC];
string accName[MAX_ACC];
double accBalance[MAX_ACC];
int txCount[MAX_ACC];


double txAmount[MAX_ACC][MAX_TX];
char txType[MAX_ACC][MAX_TX];

int totalAccounts = 0;
int nextAccNumber = 1001;


void line() {
    cout << "==========================================\n";
}

void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

double readAmount(const string &prompt) {
    double value;
    cout << prompt;
    while (!(cin >> value) || value < 0) {
        cout << "Invalid amount. Try again: ";
        clearInput();
    }
    clearInput();
    return value;
}

int readInt(const string &prompt) {
    int value;
    cout << prompt;
    while (!(cin >> value)) {
        cout << "Invalid input. Try again: ";
        clearInput();
    }
    clearInput();
    return value;
}


int findAccount(int number) {
    for (int i = 0; i < totalAccounts; i++) {
        if (accNumber[i] == number)
            return i;
    }
    return -1;
}

void recordTransaction(int index, char type, double amount) {
    if (txCount[index] < MAX_TX) {
        txType[index][txCount[index]] = type;
        txAmount[index][txCount[index]] = amount;
        txCount[index]++;
    } else {
        // history full: shift everything left to keep the latest records
        for (int j = 1; j < MAX_TX; j++) {
            txType[index][j - 1] = txType[index][j];
            txAmount[index][j - 1] = txAmount[index][j];
        }
        txType[index][MAX_TX - 1] = type;
        txAmount[index][MAX_TX - 1] = amount;
    }
}


void addAccount() {
    line();
    cout << "              ADD ACCOUNT\n";
    line();

    if (totalAccounts >= MAX_ACC) {
        cout << "Bank is full. Cannot add more accounts.\n";
        return;
    }

    cout << "Enter account holder name: ";
    getline(cin, accName[totalAccounts]);

    if (accName[totalAccounts].empty()) {
        cout << "Name cannot be empty.\n";
        return;
    }

    double deposit = readAmount("Enter opening deposit (min P500): ");
    if (deposit < MIN_BALANCE) {
        cout << "Opening deposit is below the P" << MIN_BALANCE << " minimum. Account not created.\n";
        return;
    }

    accNumber[totalAccounts] = nextAccNumber++;
    accBalance[totalAccounts] = deposit;
    txCount[totalAccounts] = 0;
    recordTransaction(totalAccounts, 'D', deposit);

    cout << "Account created! Account No.: " << accNumber[totalAccounts] << endl;
    totalAccounts++;
}

void viewAccounts() {
    line();
    cout << "             VIEW ACCOUNTS\n";
    line();

    if (totalAccounts == 0) {
        cout << "No records found.\n";
        return;
    }

    cout << left << setw(12) << "Acc No." << setw(25) << "Name" << "Balance\n";
    cout << "------------------------------------------\n";
    for (int i = 0; i < totalAccounts; i++) {
        cout << left << setw(12) << accNumber[i]
             << setw(25) << accName[i]
             << "P" << fixed << setprecision(2) << accBalance[i] << endl;
    }
}

void searchAccount() {
    line();
    cout << "            SEARCH ACCOUNT\n";
    line();

    int number = readInt("Enter account number: ");
    int index = findAccount(number);

    if (index == -1) {
        cout << "Account not found.\n";
    } else {
        cout << "Account No.: " << accNumber[index] << endl;
        cout << "Name       : " << accName[index] << endl;
        cout << "Balance    : P" << fixed << setprecision(2) << accBalance[index] << endl;
        cout << "Transactions made: " << txCount[index] << endl;
    }
}

void deposit() {
    line();
    cout << "               DEPOSIT\n";
    line();

    int number = readInt("Enter account number: ");
    int index = findAccount(number);

    if (index == -1) {
        cout << "Account not found.\n";
        return;
    }

    double amount = readAmount("Enter amount to deposit: ");
    if (amount <= 0) {
        cout << "Amount must be greater than zero.\n";
        return;
    }

    accBalance[index] += amount;
    recordTransaction(index, 'D', amount);
    cout << "Deposit successful. New balance: P" << fixed << setprecision(2) << accBalance[index] << endl;
}

void withdraw() {
    line();
    cout << "              WITHDRAW\n";
    line();

    int number = readInt("Enter account number: ");
    int index = findAccount(number);

    if (index == -1) {
        cout << "Account not found.\n";
        return;
    }

    double amount = readAmount("Enter amount to withdraw: ");

    if (amount <= 0) {
        cout << "Amount must be greater than zero.\n";
    } else if (accBalance[index] - amount < MIN_BALANCE) {
        // logical check: must keep the maintaining balance
        cout << "Denied. Account must keep a maintaining balance of P" << MIN_BALANCE << ".\n";
    } else {
        accBalance[index] -= amount;
        recordTransaction(index, 'W', amount);
        cout << "Withdrawal successful. New balance: P" << fixed << setprecision(2) << accBalance[index] << endl;
    }
}

void updateAccount() {
    line();
    cout << "            UPDATE ACCOUNT\n";
    line();

    int number = readInt("Enter account number: ");
    int index = findAccount(number);

    if (index == -1) {
        cout << "Account not found.\n";
        return;
    }

    cout << "Current name: " << accName[index] << endl;
    cout << "Enter new name: ";
    string newName;
    getline(cin, newName);

    if (newName.empty()) {
        cout << "Name cannot be empty. Update cancelled.\n";
    } else {
        accName[index] = newName;
        cout << "Account updated.\n";
    }
}

void deleteAccount() {
    line();
    cout << "            DELETE ACCOUNT\n";
    line();

    int number = readInt("Enter account number: ");
    int index = findAccount(number);

    if (index == -1) {
        cout << "Account not found.\n";
        return;
    }

    char confirm;
    cout << "Delete account of " << accName[index] << "? (Y/N): ";
    cin >> confirm;
    clearInput();

    if (confirm == 'Y' || confirm == 'y') {
        // shift all records after the deleted one to the left
        for (int i = index; i < totalAccounts - 1; i++) {
            accNumber[i] = accNumber[i + 1];
            accName[i] = accName[i + 1];
            accBalance[i] = accBalance[i + 1];
            txCount[i] = txCount[i + 1];
            for (int j = 0; j < MAX_TX; j++) {
                txAmount[i][j] = txAmount[i + 1][j];
                txType[i][j] = txType[i + 1][j];
            }
        }
        totalAccounts--;
        cout << "Account deleted.\n";
    } else {
        cout << "Deletion cancelled.\n";
    }
}

void viewTransactions() {
    line();
    cout << "         TRANSACTION HISTORY\n";
    line();

    int number = readInt("Enter account number: ");
    int index = findAccount(number);

    if (index == -1) {
        cout << "Account not found.\n";
        return;
    }

    cout << "Account: " << accName[index] << " (" << accNumber[index] << ")\n";
    cout << left << setw(6) << "No." << setw(14) << "Type" << "Amount\n";
    cout << "------------------------------------------\n";
    for (int j = 0; j < txCount[index]; j++) {
        cout << left << setw(6) << (j + 1)
             << setw(14) << (txType[index][j] == 'D' ? "Deposit" : "Withdrawal")
             << "P" << fixed << setprecision(2) << txAmount[index][j] << endl;
    }
}

void displaySummary() {
    line();
    cout << "           BANK SUMMARY\n";
    line();

    if (totalAccounts == 0) {
        cout << "No records found.\n";
        return;
    }

    double total = 0, highest = accBalance[0], lowest = accBalance[0];
    int highIndex = 0, lowIndex = 0;
    double totalDeposits = 0, totalWithdrawals = 0;

    for (int i = 0; i < totalAccounts; i++) {
        total += accBalance[i];
        if (accBalance[i] > highest) { highest = accBalance[i]; highIndex = i; }
        if (accBalance[i] < lowest)  { lowest = accBalance[i];  lowIndex = i; }

        for (int j = 0; j < txCount[i]; j++) {
            if (txType[i][j] == 'D') totalDeposits += txAmount[i][j];
            else                     totalWithdrawals += txAmount[i][j];
        }
    }

    cout << fixed << setprecision(2);
    cout << "Total accounts        : " << totalAccounts << endl;
    cout << "Total money in bank   : P" << total << endl;
    cout << "Average balance       : P" << total / totalAccounts << endl;
    cout << "Highest balance       : P" << highest << " (" << accName[highIndex] << ")\n";
    cout << "Lowest balance        : P" << lowest << " (" << accName[lowIndex] << ")\n";
    cout << "Total deposits        : P" << totalDeposits << endl;
    cout << "Total withdrawals     : P" << totalWithdrawals << endl;

    cout << "\nProjected balance after 1 year (" << INTEREST_RATE * 100 << "% interest):\n";
    for (int i = 0; i < totalAccounts; i++) {
        cout << "  " << left << setw(22) << accName[i]
             << "P" << accBalance[i] * (1 + INTEREST_RATE) << endl;
    }
}

int main() {
    int choice;

    do {
        line();
        cout << "      BANKING MANAGEMENT SYSTEM\n";
        line();
        cout << "1. Add Account\n";
        cout << "2. View Accounts\n";
        cout << "3. Search Account\n";
        cout << "4. Deposit\n";
        cout << "5. Withdraw\n";
        cout << "6. Update Account\n";
        cout << "7. Delete Account\n";
        cout << "8. Transaction History\n";
        cout << "9. Display Summary\n";
        cout << "10. Exit\n";
        line();
        choice = readInt("Enter your choice: ");

        switch (choice) {
            case 1:  addAccount();       break;
            case 2:  viewAccounts();     break;
            case 3:  searchAccount();    break;
            case 4:  deposit();          break;
            case 5:  withdraw();         break;
            case 6:  updateAccount();    break;
            case 7:  deleteAccount();    break;
            case 8:  viewTransactions(); break;
            case 9:  displaySummary();   break;
            case 10: cout << "Thank you for using the system. Goodbye!\n"; break;
            default: cout << "Invalid choice. Please select 1-10.\n";
        }
        cout << endl;
    } while (choice != 10);

    return 0;
}
