#include <iostream>
#include <string>
#include <fstream>
#include <vector>

using namespace std;

void Red() { cout << "\033[31m"; }
void Green() { cout << "\033[32m"; }
void Yellow() { cout << "\033[33m"; }
void Blue() { cout << "\033[34m"; }
void Magenta() { cout << "\033[35m"; }
void Cyan() { cout << "\033[36m"; }
void White() { cout << "\033[37m"; }
void Reset() { cout << "\033[0m"; }

class bankAccount
{
private:
    string bankName = "MABOI";
    int bankCode = 101;
    string accountHolderName;
    string accountNumber;
    string accountPassword;
    string addharNumber;
    string email;
    string phoneNumber;
    double balance = 0;
    vector<string> transactionHistory;

public:
    void savetoFile();
    void loadFromFile();
    void mainMenu();
    void createAccount();
    void loginBankAccount();
    void depositMoney();
    void withdrawMoney();
    void checkBlance();
    void accountDetails();
    void allTransactionHistory();
};

void bankAccount::savetoFile()
{
    ofstream file(accountNumber + ".txt");
    if (file.is_open())
    {
        file << accountHolderName << endl;
        file << accountNumber << endl;
        file << accountPassword << endl;
        file << addharNumber << endl;
        file << email << endl;
        file << phoneNumber << endl;
        file << balance << endl;

        for (const auto &transaction : transactionHistory)
        {
            file << transaction << endl;
        }
        file.close();
    }
    else
    {
        cout << "Error opening file!" << endl;
    }
}

void bankAccount::loadFromFile()
{
    transactionHistory.clear(); // ✅ important

    ifstream file(accountNumber + ".txt");
    if (file.is_open())
    {
        getline(file, accountHolderName);
        getline(file, accountNumber);
        getline(file, accountPassword);
        getline(file, addharNumber);
        getline(file, email);
        getline(file, phoneNumber);

        file >> balance;
        file.ignore();

        string transaction;
        while (getline(file, transaction))
        {
            transactionHistory.push_back(transaction);
        }
        file.close();
    }
    else
    {
        cout << "Error opening file!" << endl;
    }
}

void bankAccount::mainMenu()
{
    int choice;
    do
    {
        cout << "--------------------------------------------------" << endl;
        cout << " Enter 1 for Deposit Money " << endl;
        cout << " Enter 2 for Withdraw Money " << endl;
        cout << " Enter 3 for Check Balance " << endl;
        cout << " Enter 4 for Account Details " << endl;
        cout << " Enter 5 for All Transaction History " << endl;
        cout << " Enter 6 for Logout " << endl;
        cout << "--------------------------------------------------" << endl << endl;

        cout << "Enter your choice: ";
        cin >> choice;
        cin.ignore();
        system("cls");

        switch (choice)
        {
        case 1:
            depositMoney();
            break;
        case 2:
            withdrawMoney();
            break;
        case 3:
            checkBlance();
            break;
        case 4:
            accountDetails();
            break;
        case 5:
            allTransactionHistory();
            break;
        case 6:
            cout << "Logging out..." << endl;
            break;
        default:
            cout << "Invalid choice! Please try again." << endl;
        }
    } while (choice != 6);
}

void bankAccount::createAccount()
{
    Green();
    cout << "     Create Account    " << endl;
    cout << "-----------------------" << endl;

    cout << "Enter Your Full Name   : ";
    getline(cin, accountHolderName);

    cout << "Enter Email Id         : ";
    getline(cin, email);

    cout << "Enter Phone Number     : ";
    getline(cin, phoneNumber);

    cout << "Enter Addhar Number    : ";
    getline(cin, addharNumber);

    cout << "Enter Account Password : ";
    getline(cin, accountPassword);

    cout << "-----------------------" << endl;

    balance = 500.0;

    // ✅ handle bank code file properly
    ifstream file("MD_Azizullah_Bank_of_India.txt");
    if (!file.is_open())
    {
        ofstream createFile("MD_Azizullah_Bank_of_India.txt");
        createFile << 101;
        createFile.close();
        bankCode = 101;
    }
    else
    {
        file >> bankCode;
        file.close();
    }

    // update bank code file
    ofstream output("MD_Azizullah_Bank_of_India.txt");
    output << bankCode + 1;
    output.close();

    accountNumber = bankName + to_string(bankCode);

    transactionHistory.clear();
    transactionHistory.push_back("Deposit :- " + to_string(balance));

    Yellow();
    cout << "Account Created Successfully!" << endl;
    cout << "Account Number      : " << accountNumber << endl;
    cout << "Account password    : " << accountPassword << endl;
    cout << "Minimum Balance     : " << balance << endl;
    cout << "-----------------------" << endl;
    Reset();

    savetoFile();
}

void bankAccount::loginBankAccount()
{
    string enteredAccountNumber;
    string enterPassword;

    Blue();
    cout << "     Login Account     " << endl;
    cout << "-----------------------" << endl;

    cout << "Enter Account Number : ";
    getline(cin, enteredAccountNumber);

    accountNumber = enteredAccountNumber;

    ifstream file(enteredAccountNumber + ".txt"); // ✅ fixed
    if (file.is_open())
    {
        file.close();
        loadFromFile();

        cout << "Enter Account password : ";
        getline(cin, enterPassword);

        if (accountPassword == enterPassword)
        {
            cout << "Login Successful!" << endl;
            mainMenu();
        }
        else
        {
            cout << "Invalid Password!" << endl;
        }
    }
    else
    {
        cout << "Account not found!" << endl;
    }
    Reset();
}

void bankAccount::depositMoney()
{
    double amount;
    cout << "Enter Amount to Deposit : ";
    cin >> amount;
    cin.ignore();

    if (amount > 0)
    {
        balance += amount;
        transactionHistory.push_back("Deposit :- " + to_string(amount));

        savetoFile(); // ✅ save updated balance

        cout << "Deposit Successful!" << endl;
        cout << "New Balance: " << balance << endl;
    }
    else
    {
        cout << "Invalid Amount!" << endl;
    }
}

void bankAccount::withdrawMoney()
{
    double amount;
    cout << "Enter Amount to Withdraw : ";
    cin >> amount;
    cin.ignore();

    if (amount > 0 && amount <= balance)
    {
        balance -= amount;
        transactionHistory.push_back("Withdraw :- " + to_string(amount));

        savetoFile(); // ✅ save updated balance

        cout << "Withdraw Successful!" << endl;
        cout << "New Balance: " << balance << endl;
    }
    else
    {
        cout << "Invalid Amount!" << endl;
    }
}

void bankAccount::checkBlance()
{
    cout << "Current Balance : " << balance << endl;
    cout << "---------------------" << endl;
}

void bankAccount::accountDetails()
{
    Magenta();
    cout << "|----------------------------|" << endl;
    cout << "|Md Azizullah Bank of India  |" << endl;
    cout << "|----------------------------|" << endl;

    Blue();
    cout << "Account Holder Name         : " << accountHolderName << endl;
    cout << "Account Number              : " << accountNumber << endl;
    cout << "Addhar Number               : " << addharNumber << endl;
    cout << "Email Id                    : " << email << endl;
    cout << "Phone Number                : " << phoneNumber << endl;
    cout << "Current Balance             : " << balance << endl;
    cout << "----------------------------" << endl;
    Reset();
}

void bankAccount::allTransactionHistory()
{
    cout << "Transaction History :-" << endl;
    Yellow();
    cout << "----------------------------" << endl;
    cout << "Account Holder Name     : " << accountHolderName << endl;
    cout << "Account Number          : " << accountNumber << endl;

    for (const auto &transaction : transactionHistory)
    {
        cout << transaction << endl;
    }
    cout << "-----------------------------" << endl;
    Reset();
}

int main()
{
    bankAccount account;
    int choice;

    do
    {
        cout << "Welcome to Md Azizullah Bank Of India" << endl;
        cout << "-------------------------------------" << endl;
        cout << "1. Create Account" << endl;
        cout << "2. Login" << endl;
        cout << "3. Exit" << endl;
        cout << "Enter Your Choice: ";
        cin >> choice;
        cin.ignore();
        system("cls");

        switch (choice)
        {
        case 1:
            account.createAccount();
            break;
        case 2:
            account.loginBankAccount();
            break;
        case 3:
            cout << "Exiting..." << endl;
            break;
        default:
            cout << "Invalid choice. Please try again." << endl;
        }
    } while (choice != 3);

    return 0;
}
