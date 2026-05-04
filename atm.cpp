#include <iostream>
#include <fstream>
using namespace std;

struct Account {
    int id;
    string name;
    int pin;
    double balance;
};

// Function to load accounts
int loadAccounts(Account acc[]) {
    ifstream file("accounts.txt");
    int i = 0;

    while (file >> acc[i].id >> acc[i].name >> acc[i].pin >> acc[i].balance) {
        i++;
    }

    file.close();
    return i; // number of accounts
}

// Save all accounts back to file
void saveAccounts(Account acc[], int size) {
    ofstream file("accounts.txt");

    for (int i = 0; i < size; i++) {
        file << acc[i].id << " "
             << acc[i].name << " "
             << acc[i].pin << " "
             << acc[i].balance << endl;
    }

    file.close();
}

// Find account index
int login(Account acc[], int size) {
    string name;
    int pin;

    cout << "Enter Account Name: ";
    cin >> name;
    cout << "Enter PIN: ";
    cin >> pin;

    for (int i = 0; i < size; i++) {
        if (acc[i].name == name && acc[i].pin == pin) {
            return i;
        }
    }

    return -1;
}

// ATM menu
void menu(Account &user) {
    int choice;
    double amount;

    do {
        cout << "\n--- ATM MENU ---\n";
        cout << "1. Check Balance\n";
        cout << "2. Deposit\n";
        cout << "3. Withdraw\n";
        cout << "4. Change PIN\n";
        cout << "5. Exit\n";
        cout << "Choose: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Balance: " << user.balance << endl;
                break;

            case 2:
                cout << "Enter amount to deposit: ";
                cin >> amount;
                if (amount > 0) {
                    user.balance += amount;
                    cout << "Deposit successful.\n";
                }
                break;

            case 3:
                cout << "Enter amount to withdraw: ";
                cin >> amount;
                if (amount > user.balance) {
                    cout << "Insufficient balance!\n";
                } else {
                    user.balance -= amount;
                    cout << "Withdrawal successful.\n";
                }
                break;

            case 4:
                cout << "Enter new PIN: ";
                cin >> user.pin;
                cout << "PIN changed successfully.\n";
                break;

            case 5:
                cout << "Exiting...\n";
                break;

            default:
                cout << "Invalid choice.\n";
        }

    } while (choice != 5);
}

// Main function
int main() {
    Account accounts[100];
    int size = loadAccounts(accounts);

    int index = login(accounts, size);

    if (index == -1) {
        cout << "Invalid login!\n";
        return 0;
    }

    cout << "Login successful. Welcome " << accounts[index].name << "!\n";

    menu(accounts[index]);

    saveAccounts(accounts, size);

    return 0;
}