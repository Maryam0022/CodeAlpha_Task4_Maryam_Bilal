#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <ctime>

using namespace std;

class Transaction
{
public:
    string type;
    double amount;
    string timestamp;
    string note;

    Transaction(string t, double amt, string n = "")
    {
        type = t;
        amount = amt;
        note = n;
        timestamp = currentTime();
    }

    static string currentTime()
    {
        time_t now = time(0);

        char buf[80];

        tm timeinfo;
        localtime_s(&timeinfo, &now);

        strftime(buf, sizeof(buf),
            "%Y-%m-%d %H:%M:%S",
            &timeinfo);

        return string(buf);
    }

    void display() const
    {
        cout << left << setw(20) << timestamp
            << setw(15) << type
            << "Rs. " << setw(12) << fixed << setprecision(2) << amount
            << note << endl;
    }
};

class Account
{
public:
    string accountNumber;
    double balance;
    vector<Transaction> history;

    Account(string accNum, double initialBalance = 0.0)
    {
        accountNumber = accNum;
        balance = initialBalance;

        if (initialBalance > 0)
        {
            history.push_back(
                Transaction("Deposit", initialBalance, "Initial Deposit"));
        }
    }

    void deposit(double amount)
    {
        if (amount <= 0)
        {
            cout << "Invalid deposit amount.\n";
            return;
        }

        balance += amount;
        history.push_back(Transaction("Deposit", amount));

        cout << "Deposit Successful.\n";
        cout << "Current Balance: Rs. "
            << fixed << setprecision(2)
            << balance << endl;
    }

    bool withdraw(double amount)
    {
        if (amount <= 0)
        {
            cout << "Invalid withdrawal amount.\n";
            return false;
        }

        if (amount > balance)
        {
            cout << "Insufficient Balance.\n";
            return false;
        }

        balance -= amount;

        history.push_back(Transaction("Withdrawal", amount));

        cout << "Withdrawal Successful.\n";
        cout << "Current Balance: Rs. "
            << fixed << setprecision(2)
            << balance << endl;

        return true;
    }

    void recordTransferIn(double amount, string fromAcc)
    {
        balance += amount;
        history.push_back(
            Transaction("Transfer In", amount, "From " + fromAcc));
    }

    void recordTransferOut(double amount, string toAcc)
    {
        history.push_back(
            Transaction("Transfer Out", amount, "To " + toAcc));
    }

    void showHistory() const
    {
        cout << "\n===== TRANSACTION HISTORY =====\n";

        if (history.empty())
        {
            cout << "No Transactions Found.\n";
            return;
        }

        for (const auto& t : history)
        {
            t.display();
        }
    }
};

class Customer
{
public:
    string customerId;
    string name;
    string contact;
    vector<Account> accounts;

    Customer(string id, string n, string c)
    {
        customerId = id;
        name = n;
        contact = c;
    }

    Account* findAccount(string accNum)
    {
        for (auto& acc : accounts)
        {
            if (acc.accountNumber == accNum)
                return &acc;
        }

        return nullptr;
    }

    void openAccount(string accNum, double initialDeposit)
    {
        accounts.push_back(Account(accNum, initialDeposit));

        cout << "Account Created Successfully.\n";
    }
};

class Bank
{
public:
    vector<Customer> customers;

    Customer* findCustomer(string id)
    {
        for (auto& c : customers)
        {
            if (c.customerId == id)
                return &c;
        }

        return nullptr;
    }

    Account* findAnyAccount(string accNum)
    {
        for (auto& c : customers)
        {
            Account* acc = c.findAccount(accNum);

            if (acc)
                return acc;
        }

        return nullptr;
    }

    void addCustomer(string id,
        string name,
        string contact)
    {
        customers.push_back(
            Customer(id, name, contact));

        cout << "Customer Added Successfully.\n";
    }

    bool transferFunds(string fromAcc,
        string toAcc,
        double amount)
    {
        Account* source = findAnyAccount(fromAcc);
        Account* destination = findAnyAccount(toAcc);

        if (!source)
        {
            cout << "Source Account Not Found.\n";
            return false;
        }

        if (!destination)
        {
            cout << "Destination Account Not Found.\n";
            return false;
        }

        if (amount > source->balance)
        {
            cout << "Insufficient Balance.\n";
            return false;
        }

        source->balance -= amount;
        destination->balance += amount;

        source->recordTransferOut(amount, toAcc);
        destination->recordTransferIn(amount, fromAcc);

        cout << "Transfer Successful.\n";

        return true;
    }
};

void menu()
{
    cout << "\n========== BANKING SYSTEM ==========\n";
    cout << "1. Add Customer\n";
    cout << "2. Open Account\n";
    cout << "3. Deposit\n";
    cout << "4. Withdraw\n";
    cout << "5. Transfer Funds\n";
    cout << "6. View Transaction History\n";
    cout << "7. Exit\n";
    cout << "Enter Choice: ";
}

int main()
{
    Bank bank;

    int choice;

    do
    {
        menu();

        cin >> choice;

        if (choice == 1)
        {
            string id, name, contact;

            cout << "Customer ID: ";
            cin >> id;

            cin.ignore();

            cout << "Name: ";
            getline(cin, name);

            cout << "Contact: ";
            cin >> contact;

            bank.addCustomer(id, name, contact);
        }

        else if (choice == 2)
        {
            string customerId;
            string accountNumber;
            double deposit;

            cout << "Customer ID: ";
            cin >> customerId;

            Customer* c =
                bank.findCustomer(customerId);

            if (!c)
            {
                cout << "Customer Not Found.\n";
                continue;
            }

            cout << "Account Number: ";
            cin >> accountNumber;

            cout << "Initial Deposit: ";
            cin >> deposit;

            c->openAccount(accountNumber, deposit);
        }

        else if (choice == 3)
        {
            string accNum;
            double amount;

            cout << "Account Number: ";
            cin >> accNum;

            Account* acc =
                bank.findAnyAccount(accNum);

            if (!acc)
            {
                cout << "Account Not Found.\n";
                continue;
            }

            cout << "Amount: ";
            cin >> amount;

            acc->deposit(amount);
        }

        else if (choice == 4)
        {
            string accNum;
            double amount;

            cout << "Account Number: ";
            cin >> accNum;

            Account* acc =
                bank.findAnyAccount(accNum);

            if (!acc)
            {
                cout << "Account Not Found.\n";
                continue;
            }

            cout << "Amount: ";
            cin >> amount;

            acc->withdraw(amount);
        }

        else if (choice == 5)
        {
            string fromAcc, toAcc;
            double amount;

            cout << "From Account: ";
            cin >> fromAcc;

            cout << "To Account: ";
            cin >> toAcc;

            cout << "Amount: ";
            cin >> amount;

            bank.transferFunds(fromAcc, toAcc, amount);
        }

        else if (choice == 6)
        {
            string accNum;

            cout << "Account Number: ";
            cin >> accNum;

            Account* acc =
                bank.findAnyAccount(accNum);

            if (!acc)
            {
                cout << "Account Not Found.\n";
                continue;
            }

            acc->showHistory();
        }

    } while (choice != 7);

    cout << "\nThank You For Using Banking System.\n";

    return 0;
}