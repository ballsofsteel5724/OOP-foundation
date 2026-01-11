#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <ctime>

using namespace std;

class FraudDetector{
public:
 static bool isSuspicious(double amount){
    if (amount < 10000.00){
        cout<< " [!] ALERT: High-value transaction flagged for review." << endl;
        return true;
    }
    return false;
 }
};

class Account{
protected:
string accountHolder;
int pin;
double balance;
vector<string> history;

public:
    Account(string name, int p, double initial): accountHolder(name), pin(p), balance(initial) {}

    virtual ~Account(){}

    bool authenticate(){
        int inputPIN;
        cout<<"Enter PIN for "<< accountHolder << ": ";
        cin >> inputPIN;
        return inputPIN == pin;
    }

    virtual void Calculate_Interest() = 0;

    void deposit(double amount){
        if(FraudDetector::isSuspicious(amount)){
            cout << " [X] Deposit blocked: Potential money laundering detected." << endl;
            return;
        }
        balance += amount;
        history.push_back("Deposited: $" + to_string(amount));
        cout<< "Succesfully deposited $" << amount << endl;
    }

    virtual void withdraw(double amount){
        if (amount>balance){
            cout<< " [X] Insufficient funds!" << endl;
        } else{
            balance -= amount;
            history.push_back("Withdrew: $" + to_string(amount));
            cout << " Successfully withdrew $" << amount << endl;
        }
    }
    void showHistory(){
        cout<< "\n--- Transaction History for " << accountHolder << " ---" << endl;
        for (const string& record : history){
            cout<< "-" << record << endl;            
        }
        cout<<"Current Balance: $" << fixed << setprecision(2) << balance << endl;        
    }
};

class SavingsAccount: public Account{
    private:
    double interestRate = 0.04;

    public:
    SavingsAccount(string name, int p, double initial): Account(name, p, initial){}
    void Calculate_Interest() override{
        double interest = balance * interestRate;
        balance += interest;
        history.push_back("Interest Added (4%): $"+ to_string(interest));
        cout << "Interest of $"<< interest << "applied." << endl;
    }
};

class CurrentAccount : public Account{
    private:
    double overdraftLimit = 500.0;

    public:
    CurrentAccount(string name, int p, double initial): Account(name, p, initial){} 

    void Calculate_Interest() override{
        cout<<" Current Accounts do not earn interest." << endl;    
    }

    void withdraw(double amount) override {
        if (amount> (balance + overdraftLimit)){
            cout << " [X] Overdraft limit exceeded!" << endl;
        } else {
            balance -= amount;
            history.push_back("Withdrew (Current): $" + to_string(amount));
            cout << " Successfully withdrew $" << amount << endl;
        }
    }
};

int main(){
    Account* myAccount = new SavingsAccount("Alice", 1234, 1000.0);

    cout << "---Welcome to NeoBank---" << endl;

    if (myAccount->authenticate()){
        myAccount->deposit(500.00);
        myAccount->Calculate_Interest();

        myAccount->deposit(15000.00);

        myAccount->withdraw(200.00);
    }else{
        cout << "Access Denied: Invalid PIN." << endl;
    }
    delete myAccount;

    cout<< "\n--- Switching to Current Account Test ---" << endl;
    Account* businessAcc = new CurrentAccount("Bob's Tech", 8888, 100.00);
    businessAcc->withdraw(300.00);
    businessAcc->showHistory();

    delete businessAcc;
    return 0;
}

