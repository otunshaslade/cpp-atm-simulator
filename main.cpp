#include <iostream>
#include <iomanip>
#include <limits>
using namespace std;

// ---- Function Prototypes ----
void showMenu();
int getChoice();
double checkBalance(double balance);             // pass-by-value (returns the balance)
bool deposit(double &balance, double amount);    // pass-by-reference (modifies balance)
bool withdraw(double &balance, double amount);   // pass-by-reference (modifies balance)

int main() {
    double balance = 0.0; // starting balance
    bool running = true;

    cout << "Welcome to the ATM\n";

    while (running) {
        showMenu();
        int choice = getChoice();

        switch (choice) {
            case 1: {
                double current = checkBalance(balance);
                cout << fixed << setprecision(2);
                cout << "Current balance: $" << current << "\n\n";
                break;
            }
            case 2: {
                cout << "Enter amount to deposit: $";
                double amount; 
                if (!(cin >> amount)) {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "Invalid input. Please enter a number.\n\n";
                    break;
                }
                if (deposit(balance, amount)) {
                    cout << "Deposit successful.\n\n";
                } else {
                    cout << "Deposit failed. Amount must be positive.\n\n";
                }
                break;
            }
            case 3: {
                cout << "Enter amount to withdraw: $";
                double amount; 
                if (!(cin >> amount)) {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "Invalid input. Please enter a number.\n\n";
                    break;
                }
                if (withdraw(balance, amount)) {
                    cout << "Withdrawal successful.\n\n";
                } else {
                    cout << "Withdrawal failed. Check amount (must be positive and <= balance).\n\n";
                }
                break;
            }
            case 4: {
                cout << "Thank you for using the ATM. Goodbye!\n";
                running = false;
                break;
            }
            default:
                cout << "Invalid option. Please choose 1-4.\n\n";
        }
    }

    return 0;
}

// ---- Function Definitions ----
void showMenu() {
    cout << "======== ATM MENU ========\n"
         << "1. Check Balance\n"
         << "2. Deposit Money\n"
         << "3. Withdraw Money\n"
         << "4. Exit\n"
         << "==========================\n"
         << "Enter your choice: ";
}

int getChoice() {
    int choice;
    if (!(cin >> choice)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return -1; // invalid choice
    }
    return choice;
}

double checkBalance(double balance) {
    return balance; // pass-by-value; we just return the current balance
}

bool deposit(double &balance, double amount) {
    if (amount <= 0) return false; // prevent negative or zero deposit
    balance += amount;
    return true;
}

bool withdraw(double &balance, double amount) {
    if (amount <= 0) return false;     // prevent negative or zero withdrawal
    if (amount > balance) return false; // prevent overdraft
    balance -= amount;
    return true;
}