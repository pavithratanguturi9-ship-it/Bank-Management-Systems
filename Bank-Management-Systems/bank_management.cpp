
#include <iostream>
#include <fstream>
#include <cstring>
#include <limits>
using namespace std;

class Bank {
private:
    int accountNumber;
    char name[50];
    double balance;

    bool accountExists(int number) {
        ifstream file("accounts.dat", ios::binary);
        BankAccount account;

        while (file.read((char*)&account, sizeof(account))) {
            if (account.accountNumber == number) {
                file.close();
                return true;
            }
        }

        file.close();
        return false;
    }

    struct BankAccount {
        int accountNumber;
        char name[50];
        double balance;
    };

public:
    void createAccount() {
        BankAccount account;

        cout << "\nEnter Account Number: ";
        cin >> account.accountNumber;

        if (accountExists(account.accountNumber)) {
            cout << "\nAccount Already Exists!\n";
            return;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Enter Customer Name: ";
        cin.getline(account.name, 50);

        cout << "Enter Initial Balance: ";
        cin >> account.balance;

        if (account.balance < 0) {
            cout << "\nInvalid Balance!\n";
            return;
        }

        ofstream file("accounts.dat", ios::binary | ios::app);

        file.write((char*)&account, sizeof(account));
        file.close();

        cout << "\nAccount Created Successfully!\n";
    }

    void deposit() {
        int number;
        double amount;
        BankAccount account;

        cout << "\nEnter Account Number: ";
        cin >> number;

        fstream file("accounts.dat", ios::binary | ios::in | ios::out);

        bool found = false;

        streampos position;

        while (true) {
            position = file.tellg();

            if (!file.read((char*)&account, sizeof(account)))
                break;

            if (account.accountNumber == number) {
                found = true;

                cout << "Enter Deposit Amount: ";
                cin >> amount;

                if (amount <= 0) {
                    cout << "\nInvalid Amount!\n";
                } else {
                    account.balance += amount;

                    file.seekp(position);
                    file.write((char*)&account, sizeof(account));

                    cout << "\nMoney Deposited Successfully!\n";
                    cout << "Current Balance: " << account.balance << "\n";
                }

                break;
            }
        }

        file.close();

        if (!found)
            cout << "\nAccount Not Found!\n";
    }

    void withdraw() {
        int number;
        double amount;
        BankAccount account;

        cout << "\nEnter Account Number: ";
        cin >> number;

        fstream file("accounts.dat", ios::binary | ios::in | ios::out);

        bool found = false;
        streampos position;

        while (true) {
            position = file.tellg();

            if (!file.read((char*)&account, sizeof(account)))
                break;

            if (account.accountNumber == number) {
                found = true;

                cout << "Enter Withdrawal Amount: ";
                cin >> amount;

                if (amount <= 0) {
                    cout << "\nInvalid Amount!\n";
                }
                else if (amount > account.balance) {
                    cout << "\nInsufficient Balance!\n";
                }
                else {
                    account.balance -= amount;

                    file.seekp(position);
                    file.write((char*)&account, sizeof(account));

                    cout << "\nWithdrawal Successful!\n";
                    cout << "Remaining Balance: " << account.balance << "\n";
                }

                break;
            }
        }

        file.close();

        if (!found)
            cout << "\nAccount Not Found!\n";
    }

    void checkBalance() {
        int number;
        BankAccount account;

        cout << "\nEnter Account Number: ";
        cin >> number;

        ifstream file("accounts.dat", ios::binary);

        bool found = false;

        while (file.read((char*)&account, sizeof(account))) {
            if (account.accountNumber == number) {
                cout << "\n===== ACCOUNT DETAILS =====\n";
                cout << "Account Number : " << account.accountNumber;
                cout << "\nCustomer Name  : " << account.name;
                cout << "\nBalance        : " << account.balance << "\n";

                found = true;
                break;
            }
        }

        file.close();

        if (!found)
            cout << "\nAccount Not Found!\n";
    }

    void displayAccounts() {
        BankAccount account;

        ifstream file("accounts.dat", ios::binary);

        cout << "\n===== ALL BANK ACCOUNTS =====\n";

        bool found = false;

        while (file.read((char*)&account, sizeof(account))) {
            found = true;

            cout << "\nAccount Number : " << account.accountNumber;
            cout << "\nCustomer Name  : " << account.name;
            cout << "\nBalance        : " << account.balance << "\n";
        }

        file.close();

        if (!found)
            cout << "\nNo Accounts Found!\n";
    }
};

int main() {
    Bank bank;
    int choice;

    do {
        cout << "\n================================";
        cout << "\n       BANK MANAGEMENT SYSTEM";
        cout << "\n================================";
        cout << "\n1. Create Account";
        cout << "\n2. Deposit Money";
        cout << "\n3. Withdraw Money";
        cout << "\n4. Check Balance";
        cout << "\n5. Display All Accounts";
        cout << "\n6. Exit";
        cout << "\n================================";

        cout << "\nEnter Your Choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            bank.createAccount();
            break;

        case 2:
            bank.deposit();
            break;

        case 3:
            bank.withdraw();
            break;

        case 4:
            bank.checkBalance();
            break;

        case 5:
            bank.displayAccounts();
            break;

        case 6:
            cout << "\nThank You for Using Our Bank!\n";
            break;

        default:
            cout << "\nInvalid Choice! Try Again.\n";
        }

    } while (choice != 6);

    return 0;
}
