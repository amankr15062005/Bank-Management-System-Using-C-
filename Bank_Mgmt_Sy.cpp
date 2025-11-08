#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <vector>   // ✅ Added this header for std::vector
using namespace std;

class Account {
private:
    string accNo;
    string name;
    double balance;

public:
    void createAccount() {
        cout << "\nEnter Account Number: ";
        cin >> accNo;
        cout << "Enter Account Holder Name: ";
        cin.ignore();
        getline(cin, name);
        cout << "Enter Initial Deposit Amount: ";
        cin >> balance;
        cout << "\nAccount Created Successfully!\n";
    }

    void showAccount() const {
        cout << left << setw(15) << accNo 
             << setw(25) << name 
             << "Balance: " << balance << endl;
    }

    void modifyAccount() {
        cout << "\nModify Account Holder Name: ";
        cin.ignore();
        getline(cin, name);
        cout << "Modify Balance: ";
        cin >> balance;
    }

    void deposit(double amount) {
        balance += amount;
        cout << "\nAmount Deposited Successfully!\n";
    }

    void withdraw(double amount) {
        if (amount <= balance) {
            balance -= amount;
            cout << "\nAmount Withdrawn Successfully!\n";
        } else {
            cout << "\nInsufficient Balance!\n";
        }
    }

    string getAccNo() const { return accNo; }
    double getBalance() const { return balance; }

    void writeToFile(ofstream &ofs) const {
        ofs << accNo << "|" << name << "|" << balance << endl;
    }

    bool readFromLine(const string &line) {
        size_t p1 = line.find('|');
        size_t p2 = line.find('|', p1 + 1);
        if (p1 == string::npos || p2 == string::npos) return false;
        accNo = line.substr(0, p1);
        name = line.substr(p1 + 1, p2 - p1 - 1);
        balance = stod(line.substr(p2 + 1));
        return true;
    }
};

// ✅ Save all accounts to file
void saveAccounts(const vector<Account> &accounts) {
    ofstream ofs("bank_data.txt");
    for (const auto &acc : accounts)
        acc.writeToFile(ofs);
}

// ✅ Load all accounts from file
vector<Account> loadAccounts() {
    vector<Account> accounts;
    ifstream ifs("bank_data.txt");
    string line;
    while (getline(ifs, line)) {
        Account acc;
        if (acc.readFromLine(line))
            accounts.push_back(acc);
    }
    return accounts;
}

// ✅ Find account by number
int findAccountIndex(const vector<Account> &accounts, const string &accNo) {
    for (size_t i = 0; i < accounts.size(); ++i)
        if (accounts[i].getAccNo() == accNo)
            return i;
    return -1;
}

// ✅ Main function with menu
int main() {
    vector<Account> accounts = loadAccounts();
    int choice;
    string accNo;
    double amount;

    do {
        cout << "\n======= BANK MANAGEMENT SYSTEM =======";
        cout << "\n1. Create New Account";
        cout << "\n2. Deposit Money";
        cout << "\n3. Withdraw Money";
        cout << "\n4. Display All Accounts";
        cout << "\n5. Modify Account";
        cout << "\n6. Delete Account";
        cout << "\n7. Exit";
        cout << "\n--------------------------------------";
        cout << "\nEnter Your Choice: ";
        cin >> choice;

        switch (choice) {
        case 1: {
            Account acc;
            acc.createAccount();
            accounts.push_back(acc);
            saveAccounts(accounts);
            break;
        }
        case 2: {
            cout << "\nEnter Account Number: ";
            cin >> accNo;
            int index = findAccountIndex(accounts, accNo);
            if (index != -1) {
                cout << "Enter Amount to Deposit: ";
                cin >> amount;
                accounts[index].deposit(amount);
                saveAccounts(accounts);
            } else
                cout << "\nAccount Not Found!\n";
            break;
        }
        case 3: {
            cout << "\nEnter Account Number: ";
            cin >> accNo;
            int index = findAccountIndex(accounts, accNo);
            if (index != -1) {
                cout << "Enter Amount to Withdraw: ";
                cin >> amount;
                accounts[index].withdraw(amount);
                saveAccounts(accounts);
            } else
                cout << "\nAccount Not Found!\n";
            break;
        }
        case 4: {
            cout << "\n===== Account List =====\n";
            for (const auto &acc : accounts)
                acc.showAccount();
            break;
        }
        case 5: {
            cout << "\nEnter Account Number to Modify: ";
            cin >> accNo;
            int index = findAccountIndex(accounts, accNo);
            if (index != -1) {
                accounts[index].modifyAccount();
                saveAccounts(accounts);
            } else
                cout << "\nAccount Not Found!\n";
            break;
        }
        case 6: {
            cout << "\nEnter Account Number to Delete: ";
            cin >> accNo;
            int index = findAccountIndex(accounts, accNo);
            if (index != -1) {
                accounts.erase(accounts.begin() + index);
                saveAccounts(accounts);
                cout << "\nAccount Deleted Successfully!\n";
            } else
                cout << "\nAccount Not Found!\n";
            break;
        }
        case 7:
            cout << "\nExiting... Have a nice day!\n";
            break;
        default:
            cout << "\nInvalid Choice!\n";
        }
    } while (choice != 7);

    return 0;
}