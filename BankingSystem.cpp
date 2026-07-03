#include<iostream>
#include<string>
#include<vector>
#include<iomanip>
using namespace std;

class Transaction{
    private:
        string operation;
        float amount;
    public:
        Transaction(string t = "",float a = 0 ){
            operation = t;
            amount = a;
        }
        void displayTransaction() const{
            cout<<left<<operation<<setw(10)<<amount<<"Rs."<<endl;
        }
};

class Customer{
    protected:
        string name;
        int Customer_ID;
    public:
        Customer(string name , int id){
            this->name = name;
            Customer_ID = id;
        }
        void displayCustomer() const {
            cout<<"Name : "<<name<<endl;
            cout<<"Customer_ID : "<<Customer_ID<<endl;
        }
};
class Account:public Customer{
    private:
        int accountNo;
        float balance;
        vector<Transaction> history;
    public:
        Account(): Customer("", 0), accountNo(0), balance(0), history() {
        }
        Account(string a,int b ,int c,float d)
            : Customer(a,b), accountNo(c), balance(d), history() {
        }
        void deposit(float amt){
            balance += amt;
                history.push_back(Transaction("Deposit : ",amt));
                cout<<"deposit successful : "<<endl;
        }
        void withdraw(float amt){
            if(balance < amt)
                cout<<"Insufficient Balance : "<<endl;
            else{
                balance -= amt;
                history.push_back(Transaction("Withdraw : ",amt));
                cout<<"Withdraw successful : "<<endl;
            }
        }
        void fund_transfer(Account &receiver ,float amt){
            if(balance >= amt){
                balance-= amt;
                receiver.balance+= amt;
                history.push_back(Transaction("Fund Transfer : ",amt));
                receiver.history.push_back(Transaction("Received : ", amt));
                cout<<"Transfer successful : "<<endl;
            }
            else{
                cout<<"Transfer Declined : "<<endl;
            }
        }
        void displayAccount() const {
            displayCustomer();
            cout<<"Account Number : "<<accountNo<<endl;
            cout<<"Total Balance : Rs. "<<balance<<endl;
        }
        void showTransactions() const{
            cout << "\nTransaction History\n";

            if(history.empty())
            {
                cout<<"No Transactions\n";
                return;
            }
            for (const auto &t : history)
                t.displayTransaction();
        }
            
};
int main(){
    Account a1("Priya",123456,123,200000.567);
    Account a2("Riya",123786,439,180000.227);
    a1.deposit(200.0);
    a1.withdraw(1000.89);
    a1.fund_transfer(a2,100000.0);

    cout << "\nAccount 1 Details\n";
    a1.displayAccount();
    a1.showTransactions();

    cout << "\n---------------------------\n";

    cout << "\nAccount 2 Details\n";
    a2.withdraw(399.990);
    a2.displayAccount();
    a2.showTransactions();
    return 0;
}