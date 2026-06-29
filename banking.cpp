#include <iostream>
#include <vector>
using namespace std;

// ================= BASE CLASS =================

class BankAccount
{
private:
    int accountNumber;
    string accountHolderName;
    double balance;

public:
    // Constructor
    BankAccount(int accNo, string name, double bal)
    {
        accountNumber = accNo;
        accountHolderName = name;
        balance = bal;
    }

    // Virtual Destructor
    virtual ~BankAccount() {}

    // Deposit
    virtual void deposit(double amount)
    {
        if (amount <= 0)
        {
            cout << "Invalid Deposit Amount!\n";
            return;
        }

        balance += amount;
        cout << "Amount Deposited Successfully!\n";
    }

    // Withdraw
    virtual void withdraw(double amount)
    {
        if (amount <= 0)
        {
            cout << "Invalid Withdrawal Amount!\n";
            return;
        }

        if (amount <= balance)
        {
            balance -= amount;
            cout << "Amount Withdrawn Successfully!\n";
        }
        else
        {
            cout << "Insufficient Balance!\n";
        }
    }

    // getter

    double getBalance()
    {
        return balance;
    }

    // setter

    void setBalance(double bal)
    {
        balance = bal;
    }

    virtual void calculateInterest() = 0;

    // display all details

    virtual void displayAccountInfo()
    {
        cout << "\nAccount Number : " << accountNumber;
        cout << "\nAccount Holder : " << accountHolderName;
        cout << "\nBalance        : " << balance << endl;
    }
};

// derived from the bas class bank account
// ================= SAVINGS ACCOUNT =================

class SavingsAccount : public BankAccount
{
private:
    double interestRate;

public:
    // parameterized constructor
    SavingsAccount(int accNo, string name, double bal, double rate)
        : BankAccount(accNo, name, bal)
    {
        interestRate = rate;
    }

    // calculate interest
    void calculateInterest() override
    {
        double interest = getBalance() * interestRate / 100;
        cout << "Interest Amount : " << interest << endl;
    }

    // display all information
    void displayAccountInfo() override
    {
        cout << "\n========== Savings Account ==========";
        BankAccount::displayAccountInfo();
        cout << "Interest Rate  : " << interestRate << "%\n";
    }
};

// derived from the bas class bank account

// ================= CHECKING ACCOUNT =================

class CheckingAccount : public BankAccount
{
private:
    double overdraftLimit;

public:
    // parameterized constructor
    CheckingAccount(int accNo, string name, double bal, double limit)
        : BankAccount(accNo, name, bal)
    {
        overdraftLimit = limit;
    }

    // Checks if a withdrawal exceeds the overdraft limit.

    bool checkOverdraft(double amount)
    {
        return amount <= (getBalance() + overdraftLimit);
    }

    // withdraw method

    void withdraw(double amount) override
    {
        if (amount <= 0)
        {
            cout << "Invalid Withdrawal Amount!\n";
            return;
        }

        if (checkOverdraft(amount))
        {
            setBalance(getBalance() - amount);
            cout << "Withdrawal Successful!\n";
        }
        else
        {
            cout << "Overdraft Limit Exceeded!\n";
        }
    }

    // calculate Interest

    void calculateInterest() override
    {
        cout << "Checking Account does not provide interest.\n";
    }

    // display account information
    void displayAccountInfo() override
    {
        cout << "\n========== Checking Account ==========";
        BankAccount::displayAccountInfo();
        cout << "Overdraft Limit : " << overdraftLimit << endl;
    }
};

// derived from the bas class bank account
// ================= FIXED DEPOSIT ACCOUNT =================

class FixedDepositAccount : public BankAccount
{
private:
    int term;

public:
    // parameterized constructor
    FixedDepositAccount(int accNo, string name, double bal, int t)
        : BankAccount(accNo, name, bal)
    {
        term = t;
    }

    // calculate Interest

    void calculateInterest() override
    {
        double interest = getBalance() * 0.08 * term / 12;
        cout << "Fixed Deposit Interest : " << interest << endl;
    }

    // display Account Information

    void displayAccountInfo() override
    {
        cout << "\n======= Fixed Deposit Account =======";
        BankAccount::displayAccountInfo();
        cout << "Term (Months) : " << term << endl;
    }
};

// ================= MAIN FUNCTION =================

int main()
{
    vector<BankAccount *> accounts;

    accounts.push_back(new SavingsAccount(101, "Muskan", 10000, 5));
    accounts.push_back(new CheckingAccount(102, "Riya", 15000, 5000));
    accounts.push_back(new FixedDepositAccount(103, "Priyal", 20000, 12));

    int choice;

    // Menu-driven interface for banking operations

    do
    {
        cout << "\n\n========== BANKING SYSTEM ==========\n";

        cout << "1. Display All Accounts\n";
        cout << "2. Deposit\n";
        cout << "3. Withdraw\n";
        cout << "4. Calculate Interest\n";
        cout << "0. Exit\n";
        cout << "Enter Choice: ";
        cin >> choice;

        int accIndex;
        double amount;

        // handle user choice using switch statement

        switch (choice)
        {
            // handle display all accounts case
        case 1:
            for (int i = 0; i < accounts.size(); i++)
            {
                cout << "\nAccount Index : " << i << endl;
                accounts[i]->displayAccountInfo();
            }
            break;

            // handle deposit case
        case 2:
            cout << "Enter Account Index (0-" << accounts.size() - 1 << "): ";
            cin >> accIndex;

            if (accIndex >= 0 && accIndex < accounts.size())
            {
                cout << "Enter Amount: ";
                cin >> amount;
                accounts[accIndex]->deposit(amount);
            }
            else
            {
                cout << "Invalid Account Index!\n";
            }
            break;

            // handle withdraw case
        case 3:
            cout << "Enter Account Index (0 " << accounts.size() - 1 << "): ";
            cin >> accIndex;

            if (accIndex >= 0 && accIndex < accounts.size())
            {
                cout << "Enter Amount: ";
                cin >> amount;
                accounts[accIndex]->withdraw(amount);
            }
            else
            {
                cout << "Invalid Account Index!\n";
            }
            break;
            // handle calculate interest case
        case 4:
            cout << "Enter Account Index (0-" << accounts.size() - 1 << "): ";
            cin >> accIndex;

            if (accIndex >= 0 && accIndex < accounts.size())
            {
                accounts[accIndex]->calculateInterest();
            }
            else
            {
                cout << "Invalid Account Index!\n";
            }
            break;

            // handle exit case

        case 0:
            cout << "\nThank You for Using the Banking System!\n";
            break;

        default:
            cout << "Invalid Choice!\n";
        }

    } while (choice != 0);

    // Free Memory

    for (int i = 0; i < accounts.size(); i++)
    {
        delete accounts[i];
    }

    return 0;
}