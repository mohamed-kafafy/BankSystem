#include <iostream> // input / output
#include <iomanip> // order numbers from 2------> 2.00
#include <fstream> // Save To Excle
#include <vector> // Dinamic Array
#include <string> // for texts
using namespace std;
class Account{
  protected: // class that will inharite will use it
      float balance;
      int accNum;
      string ownerName;

  public:
      Account(int accNum, string name, float initialBalance){
        this ->accNum = accNum;
        this ->balance = initialBalance;
        this ->ownerName = name;
      }
      float getBalance(){ 
        return balance;
      }
      int getAccNum(){
        return accNum;
      }
      string getOwnerName(){
        return ownerName;
      }
      virtual void showBalance(){ // virtual means that the function can change the class that will inharite
        cout<<"Name : "<<ownerName<<endl;
        cout <<"Account Number : "<<accNum<<endl;
        cout <<"Balance: $"<<setprecision(2)<<fixed<<balance<<endl; // iomanip
      }
      void deposit(float amount){
        if(amount > 0){
          balance += amount;
        }
      }
      void withdraw(float amount){
        if(amount > 0 && amount <= balance){
          balance -= amount;
        }
        else{
          cout<<"Invalid Amount !"<<endl;
        }
      }
};
class SavingsAccount : public Account{
  private:
  float interestRate; // معدل الفائدة
  public:
      SavingsAccount(int accNum, string name, float initialBalance, float rate)
      : Account(accNum, name,initialBalance)
      {
        interestRate = rate;
      }
      void applyInterest(){
        float interest = balance * interestRate;
        deposit(interest);
      }
      void showBalance() override{
        cout <<"Type : Savings ";
          Account::showBalance();
      }
};
class CheckingAccount : public Account{
  private:
    float overdraftLimit;
  public:
      CheckingAccount(int accNum, string name, float initialBalance, float overdraft)
: Account(accNum,name,initialBalance)
{
  overdraftLimit = overdraft;
}
void withdraw(float amount){
  if (amount > 0 && amount <= balance + overdraftLimit)
  {
    balance -= amount;
  }
  else{
    cout<<"Exceed Overdraft Limit !"<<endl;
  }
}
void showBalance()override{
  cout<<"Type : Checking";
  Account::showBalance();
}
    };
    void saveToCSV(vector<Account*> accounts){
      ofstream file("accounts.csv");
      file << "Type,Account Number,Owner Name,Balance" << endl;
      for(int i = 0; i < accounts.size(); i++){
        if(dynamic_cast<SavingsAccount*>(accounts[i]))
        {
          file<<"Savings, ";
        }
        else{
          file <<"Checkings, ";
        }
        file << accounts[i] ->getAccNum()<<","
        <<accounts[i] ->getOwnerName()<<","
        << accounts[i]->getBalance() << endl;
      }
      file.close();
      cout<<"Saved To Accounts.csv Successfully!"<<endl;
    }

int main(){
  vector<Account*> accounts;
  int choise;
  do{
    cout<<"\n1. Add Savings Account"<<endl;
    cout<<"2. Add Checking Account "<<endl;
    cout<<"3. Show All Accounts"<<endl;    
    cout << "4. Withdraw" << endl;
    cout << "5. Deposit" << endl;
    cout<<"6. Save To Excle"<<endl;

    
    cout <<"0. Exit"<<endl;
    cin>>choise;
    if (choise == 1){
      int num;
      string name;
      float balance , rate;
      cout <<"Account Number: ";
      cin>>num;
      cout<<"Name : ";
      cin>>name;
      cout <<"Initenial Balance : ";
      cin>>balance;
      cout<<"Interest Rate : ";
      cin>>rate;
      accounts.push_back(new SavingsAccount(num, name, balance, rate));
      
    }
    else if(choise == 2){
      int num;
      string name;
      float balance, overdraft;
      cout <<"Account Number : ";
      cin>>num;
      cout<<"Name : ";
      cin>>name;
      cout <<"Initial Balance : ";
      cin>>balance;
      cout<<"Overdraft Limit : ";
      cin>>overdraft;
      accounts.push_back(new CheckingAccount(num, name, balance, overdraft));
    }
    else if(choise == 3){
      for(int i = 0; i < accounts.size(); i++){
          accounts[i] ->showBalance();
      }
    }
    else if(choise == 4){
    int num;
    float amount;
    cout << "Account Number: "; cin >> num;
    cout << "Amount to Withdraw: "; cin >> amount;
    
    for(int i = 0; i < accounts.size(); i++){
        if(accounts[i]->getAccNum() == num){
            accounts[i]->withdraw(amount);
            accounts[i]->showBalance();
        }
    }
}
else if(choise == 5){
    int num;
    float amount;
    cout << "Account Number: "; cin >> num;
    cout << "Amount to Deposit: "; cin >> amount;
    
    for(int i = 0; i < accounts.size(); i++){
        if(accounts[i]->getAccNum() == num){
            accounts[i]->deposit(amount);
            accounts[i]->showBalance();
        }
    }
}
    else if(choise == 6){
      saveToCSV(accounts);
    }
    
  }
  while(choise != 0);
return 0;
}