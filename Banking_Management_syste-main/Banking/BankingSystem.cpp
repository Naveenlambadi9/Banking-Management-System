#include <iostream>
#include <vector>
using namespace std;

class BankAccount {
private:
    string name;
    int accountNum;
    double balance;

public:
    BankAccount(string n, int ac, double bal) {
        name = n;
        accountNum = ac;
        balance = bal;
    }

    string getName() { return name; }
    int getAccountNum() { return accountNum; }
    double getBalance() { return balance; }

    void deposit(double amount) { balance += amount; }
    void withdraw(double amount) {
        if (balance >= amount) {
            balance -= amount;
            cout << "Withdraw Successful!\n";
        } else {
            cout << "Insufficient Balance!\n";
        }
    }
};

class BankManagement {
private:
    vector<BankAccount> accounts;

public:
    void AddAccount(string name, int accountNum, double balance) {
        accounts.push_back(BankAccount(name, accountNum, balance));
        cout << "Account Created Successfully!\n";
    }

    void showAllAccounts() {
        if (accounts.empty()) {
            cout << "No accounts found.\n";
            return;
        }
        for (auto &acc : accounts) {
            cout << "Name: " << acc.getName()
                 << " | Account Number: " << acc.getAccountNum()
                 << " | Balance: " << acc.getBalance() << endl;
        }
    }

    BankAccount* findAccount(int accountNum) {
        for (auto &acc : accounts) {
            if (acc.getAccountNum() == accountNum) return &acc;
        }
        return nullptr;
    }
};

int main() {
    BankManagement bank;
    int choice;
    char op;

    do {
        cout << "\n::Bank Management System::\n";
        cout << "1. Create New Account\n";
        cout << "2. Show All Accounts\n";
        cout << "3. Deposit Money\n";
        cout << "4. Withdraw Money\n";
        cout << "5. Exit\n";
        cout << "Enter Your Choice: ";
        cin >> choice;

        switch (choice) {
            case 1: {
                string name;
                int accNum;
                double bal;
                cout << "Enter Name: ";
                cin >> name;
                cout << "Enter Account Number: ";
                cin >> accNum;
                cout << "Enter Initial Balance: ";
                cin >> bal;
                bank.AddAccount(name, accNum, bal);
                break;
            }
            case 2:
                bank.showAllAccounts();
                break;
            case 3: {
                int accNum;
                double amount;
                cout << "Enter Account Number: ";
                cin >> accNum;
                BankAccount* acc = bank.findAccount(accNum);
                if (acc) {
                    cout << "Enter Amount to Deposit: ";
                    cin >> amount;
                    acc->deposit(amount);
                    cout << "Deposit Successful!\n";
                } else {
                    cout << "Account not found!\n";
                }
                break;
            }
            case 4: {
                int accNum;
                double amount;
                cout << "Enter Account Number: ";
                cin >> accNum;
                BankAccount* acc = bank.findAccount(accNum);
                if (acc) {
                    cout << "Enter Amount to Withdraw: ";
                    cin >> amount;
                    acc->withdraw(amount);
                } else {
                    cout << "Account not found!\n";
                }
                break;
            }
            case 5:
                cout << "Exiting...\n";
                return 0;
            default:
                cout << "Invalid choice!\n";
        }

        cout << "Do you want to continue? (y/n): ";
        cin >> op;
    } while (op == 'y' || op == 'Y');

    return 0;
}
