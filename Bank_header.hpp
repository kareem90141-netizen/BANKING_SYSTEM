#include<iostream>
#include<fstream>
#include<vector>
#include<iomanip>
#include<map>
#include<limits>
#include<sstream>
using namespace std;

#define MIN_BALANCE 500


typedef struct 
{
    long num;
    string type;   //transaction type
    double money;
    double amount_befor;
    double amount_after;
    string description;
}Transaction;

//Custom exceptions
class insufficient 
{
    public:
    void message()
    {
        cout<<"\n❌ INSUFFICIENT BALANCE! Minimum balance of Rs."<<MIN_BALANCE<<" must be maintained."<<endl;
    }
};

class runtime 
{
    public:
    void message()
    {
        cout<<"\n❌ ERROR: Account number not found in the system."<<endl;

    }
};
class invalidAmount 
{
    public:
    void message()
    {
        cout<<"\n❌ ERROR: Invalid amount. Amount must be greater than 0."<<endl;
    }
};
class invalidPIN
{
    public:
    void message()
    {
        cout<<"\n❌ ERROR: Invalid PIN. Access denied."<<endl;
    }
};
class Frozen 
{
    public:
    void message()
    {
        cout<<"❌ Account is frozen. Cannot perform transactions."<<endl;
    }
};

enum AccountType {SAVINGS,CURRENT};

class Account 
{
    long Acc_number;
    string first_name;
    string last_name;
    double balance;
    string pin;

    AccountType acc_type;
    string creation_date;
    bool is_frozen;
    static long Next_Acc_number;

    vector<Transaction>history;

    public:
    Account(){}
    Account(string fname,string lname,double balance,string pin,AccountType type=SAVINGS);

    //==========Accessors============
    long get_Acc_no() {return Acc_number;}
    string get_Firstname() {return first_name;}
    string get_Lastname() {return last_name;}
    double get_balance() {return balance;}
    bool get_FreezeStatus() {return is_frozen;}
    
    string get_AccountType()
    {
        if(acc_type==SAVINGS)  return "SAVINGS";
        else  return "CURRENT";
    }

    //========PIN MANAGEMENT==========
    bool verifyPIN(string input_pin) {return pin==input_pin;}
    void changePIN(string oldpin,string new_pin);

    //===========FUNCTIONS==============
    void Deposit(double amount,string desc="Cash Deposit");
    void Withdraw(double amount,string desc="Cash Withdrawl");
    void Transfer(double amount,long to_acc);
    void Show_Transactions();
    void FreezeAccount() {is_frozen = true;}
    void UnfreezeAccount() {is_frozen=false;}

    static void setlastAccountnumber(long Acc_number);
    static long getlastAccountNumber();

    friend ofstream & operator<<(ofstream &ofs,Account &acc);
    friend ifstream & operator>>(ifstream &ifs,Account &acc);
    friend ostream & operator<<(ostream &os,Account &acc);
    friend class Bank;

};

class Bank
{
    private:
    map<long,Account>accounts;
    void savetofile();
    void loadfromfile();


    public:
    Bank();
    Account Open_Account(string fname,string lname,double balance,string pin,AccountType type);
    Account Deposit(long acc_num,double amount,string pin);
    Account Withdraw(long acc_num,double amount,string pin);
    void Transfer(long acc_num,long to_acc,double amount,string pin);
    Account BalanceEnquiry(long acc_num,string pin);
    void ShowAll();
    void FreezeAccount(long acc_num,string pin);
    void UnfreezeAccount(long acc_num,string pin);
    void ChangePIN(long acc_num,string old,string pin);
    void ShowAllTransactions_Admin(string admin_password);
    void CloseAccount(long acc_num);
};