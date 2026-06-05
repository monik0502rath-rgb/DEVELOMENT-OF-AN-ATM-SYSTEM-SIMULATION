#include <iostream>
#include <fstream>
#include <string>
#include <cstdio>
using namespace std;
class User {
private:
    string name;
    string accNo;
    string pin;
    float balance;

public:
    User(string n = "", string acc = "", string p = "", float bal = 0.0) {
        name = n;
        accNo = acc;
        pin = p;
        balance = bal;
    }

    string getAccNo() 
    { return accNo; }

    string getPin() 
    { return pin; }

    string getName() 
    { return name; }

    float getBalance() 
    { return balance; }

    void setBalance(float newBalance) 
    { balance = newBalance; }
};

class BankSystem {
private:
    string currentUserAcc;

    void updateFile(string targetAcc, float newBalance, string receiverAcc = "", float receiverNewBal = 0) {
    string name, acc, pin;
    float bal;
    ifstream fin("users.txt");
    ofstream temp("temp.txt");

    while (fin >> name >> acc >> pin >> bal) {
    if (acc == targetAcc) {
        temp << name << " " << acc << " " << pin << " " << newBalance << endl;
    } 
    else if (receiverAcc != "" && acc == receiverAcc) {
        temp << name << " " << acc << " " << pin << " " << receiverNewBal << endl;
    } 
    else {
        temp << name << " " << acc << " " << pin << " " << bal << endl;
    }}
    fin.close();
    temp.close();
    remove("users.txt");
    rename("temp.txt", "users.txt");
}
    float getCurrentBalance() {
    string name, acc, pin;
    float bal;
    ifstream fin("users.txt");
    while (fin >> name >> acc >> pin >> bal) {
    if (acc == currentUserAcc) {
        fin.close();
        return bal;
    }}
    fin.close();
    return 0.0;  }

public:
    void registerUser() {
    string name, accNo, pin;

    cout << "\n----------- NEW ACCOUNT ---------";
    cout << "\nEnter Name: "; cin >> name;
    cout << "Enter 8-digit Account No: "; cin >> accNo;
    cout << "Enter 4-digit PIN: "; cin >> pin;

    if (accNo.length() == 8 && pin.length() == 4) {
    ofstream fout("users.txt", ios::app);
    fout << name << " " << accNo << " " << pin << " " << 0.0 << endl;
    fout.close();
    cout << "\nRegistration Successful\n";
    } 
    else {
        cout << "\nInvalid input format!\n";
    }
}

    bool login() {
    string inputAcc, inputPin, name, acc, pin;
    float bal;

    cout << "\n----------- LOGIN ---------";
    cout << "\nEnter Account No: "; cin >> inputAcc;
    cout << "Enter PIN: "; cin >> inputPin;

    ifstream fin("users.txt");
    while (fin >> name >> acc >> pin >> bal) {
    if (acc == inputAcc && pin == inputPin) {
        currentUserAcc = acc;
        cout << "\nLogin Successful! Welcome, " << name << "\n";
        fin.close();
        return true;
    }
}
    fin.close();
    cout << "\nInvalid Credentials!\n";
    return false;
}

    void deposit() {
float amount;
    cout << "\nEnter Amount to Deposit: "; cin >> amount;

    float newBal = getCurrentBalance() + amount;
    updateFile(currentUserAcc, newBal);

    cout << "\nDeposit Successful. New Balance: " << newBal << endl;
    logTransaction("Deposit", amount);
}

    void withdraw() {
    float amount;
    float currentBal = getCurrentBalance();
    cout << "\nCurrent Balance: " << currentBal;
    cout << "\nEnter Amount to Withdraw: "; cin >> amount;

    if (amount > currentBal) {
        cout << "\nInsufficient Funds!\n";
        return;
    }

    float newBal = currentBal - amount;
    updateFile(currentUserAcc, newBal);
    cout << "\nWithdrawal Successful. Remaining: " << newBal << endl;
    logTransaction("Withdraw", amount);}

    void transfer() {
    string receiverAcc, name, acc, pin;
    float amount, recBal;
    bool found = false;

    cout << "\nEnter Receiver Account No: "; cin >> receiverAcc;
    cout << "Enter Amount: "; cin >> amount;

    float senderBal = getCurrentBalance();
    if (amount > senderBal) {
        cout << "\nInsufficient Balance!\n";
        return;
    }

    ifstream fin("users.txt");
    while (fin >> name >> acc >> pin >> recBal) {
    if (acc == receiverAcc) {
        found = true;
        break;
        }
    }
    fin.close();

    if (found) {
        updateFile(currentUserAcc, senderBal - amount, receiverAcc, recBal + amount);
        cout << "\nTransfer Successful!\n";
        logTransaction("Transfer_To_" + receiverAcc, amount);
        } 
    else {
        cout << "\nReceiver Not Found!\n";
    }
}

    void logTransaction(string type, float amount) {
    ofstream history("history.txt", ios::app);
    history << currentUserAcc << " " << type << " " << amount << endl;
    history.close();
}

    void showHistory() {
    string acc, type;
    float amt;
    ifstream fin("history.txt");

    cout << "\n--- TRANSACTION HISTORY ---\n";
    while (fin >> acc >> type >> amt) {
    if (acc == currentUserAcc) {
        cout << type << " : " << amt << endl;
    }
    }
    fin.close();
}

    void showBalance() {
    cout << "\nYour Current Balance: " << getCurrentBalance() << endl;
    }
};

int main() {
    BankSystem atm;
    int choice;

    do {
        cout << "\n--- GLOBAL BANKING SYSTEM ---";
        cout << "\n1. Register";
        cout << "\n2. Login";
        cout << "\n3. Exit";
        cout << "\nEnter choice: ";
        cin >> choice;

    if (choice == 1) {
        atm.registerUser();
    } 
    else if (choice == 2) {
    if (atm.login()) {
        int subChoice;
    do {
        cout << "\n--- ATM MENU ---";
        cout << "\n1. Deposit";
        cout << "\n2. Withdraw";
        cout << "\n3. Balance";
        cout << "\n4. Transfer Money";
        cout << "\n5. History";
        cout << "\n6. Logout";
        cout << "\nEnter choice: ";
        cin >> subChoice;
    switch (subChoice) {
        case 1: atm.deposit(); break;
        case 2: atm.withdraw(); break;
        case 3: atm.showBalance(); break;
        case 4: atm.transfer(); break;
        case 5: atm.showHistory(); break;
        case 6: cout << "\nLogging out...\n"; break;
        }
    } 
    while (subChoice != 6);
    }
    }
} 
while (choice != 3);

    cout << "\nThank you!\n";
    return 0;
}
