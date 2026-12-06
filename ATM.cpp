#include <iostream>
#include <string>

using namespace std;

// Global Variables
double balance = 1000.0;

string history[100];
int historyCount = 0;

// Function Prototypes
bool login();
void showMenu();
void checkBalance();
void depositMoney();
void withdrawMoney();
void showHistory();
void addTransaction(string transaction);

int main()
{
    if (!login())
    {
        cout << "\nToo many incorrect PIN attempts.\n";
        cout << "Account temporarily locked.\n";
        return 0;
    }

    int choice;

    do
    {
        showMenu();

        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            checkBalance();
            break;

        case 2:
            depositMoney();
            break;

        case 3:
            withdrawMoney();
            break;

        case 4:
            showHistory();
            break;

        case 5:
            cout << "\nThank you for using our ATM.\n";
            break;

        default:
            cout << "\nInvalid choice. Try again.\n";
        }

    } while (choice != 5);

    return 0;
}

bool login()
{
    const int correctPIN = 1234;
    int pin;

    for (int attempts = 1; attempts <= 3; attempts++)
    {
        cout << "Enter ATM PIN: ";
        cin >> pin;

        if (pin == correctPIN)
        {
            cout << "\nLogin Successful!\n";
            return true;
        }

        cout << "Incorrect PIN.\n";
        cout << "Attempt " << attempts << " of 3\n";
    }

    return false;
}

void showMenu()
{
    cout << "\n=================================\n";
    cout << "         ATM SYSTEM\n";
    cout << "=================================\n";
    cout << "1. Check Balance\n";
    cout << "2. Deposit Money\n";
    cout << "3. Withdraw Money\n";
    cout << "4. Transaction History\n";
    cout << "5. Exit\n";
    cout << "=================================\n";
}

void checkBalance()
{
    cout << "\nCurrent Balance: $" << balance << endl;
}

void depositMoney()
{
    double amount;

    cout << "\nEnter deposit amount: $";
    cin >> amount;

    if (amount <= 0)
    {
        cout << "Invalid amount.\n";
        return;
    }

    balance += amount;

    addTransaction("Deposited $" + to_string((int)amount));

    cout << "Deposit Successful!\n";
    cout << "Updated Balance: $" << balance << endl;
}

void withdrawMoney()
{
    double amount;

    cout << "\nEnter withdrawal amount: $";
    cin >> amount;

    if (amount <= 0)
    {
        cout << "Invalid amount.\n";
        return;
    }

    if (amount > balance)
    {
        cout << "Insufficient Balance!\n";
        return;
    }

    balance -= amount;

    addTransaction("Withdrawn $" + to_string((int)amount));

    cout << "Withdrawal Successful!\n";
    cout << "Remaining Balance: $" << balance << endl;
}

void addTransaction(string transaction)
{
    history[historyCount] = transaction;
    historyCount++;
}

void showHistory()
{
    cout << "\n========== TRANSACTION HISTORY ==========\n";

    if (historyCount == 0)
    {
        cout << "No transactions available.\n";
        return;
    }

    for (int i = 0; i < historyCount; i++)
    {
        cout << i + 1 << ". " << history[i] << endl;
    }
}