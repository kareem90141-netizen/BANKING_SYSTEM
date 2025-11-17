#include "Bank_header.hpp"

void clear_Input()
{
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}
bool isValidAmount(double amount)
{
    return amount>0;
}

int main()
{
    Bank b;
    Account acc;

    int choice;
    string fname,lname,pin,old_pin,new_pin;
    long account_num,to_account;
    double balance,amount;
    int acc_type_choice;

    cout<<"\n╔════════════════════════════════════════════════════════╗"<<endl;
    cout<<"║        WELCOME TO ADVANCED BANKING SYSTEM             ║"<<endl;
    cout<<"╚════════════════════════════════════════════════════════╝"<<endl;

    do 
    {
        cout<<"\n┌─────────────── MAIN MENU ───────────────┐"<<endl;
        cout<<"│  1.  Open New Account                   │"<<endl;
        cout<<"│  2.  Deposit Money                      │"<<endl;
        cout<<"│  3.  Withdraw Money                     │"<<endl;
        cout<<"│  4.  Transfer Money                     │"<<endl;
        cout<<"│  5.  Balance Enquiry                    │"<<endl;
        cout<<"│  6.  Freeze Account                     │"<<endl;
        cout<<"│  7.  Unfreeze Account                   │"<<endl;
        cout<<"│  8.  Change PIN                         │"<<endl;
        cout<<"│  9.  Show All Accounts                  │"<<endl;
        cout<<"│  10. Transaction History                │"<<endl;
        cout<<"│  11. View All Transactions(admin)       │"<<endl;
        cout<<"|  12. Close Account                      |"<<endl;
        cout<<"└─────────────────────────────────────────┘"<<endl;
        cout<<"Enter your choice"<<endl;
        cin>>choice;
        if(cin.fail())
        {
            clear_Input();
            cout<<"❌ Invalid input! Please enter a number."<<endl;
            continue;

        }
        switch(choice)
        {
            case 1:
                cout<<"\n======OPEN NEW ACCOUNT===="<<endl;
                cout<<"Enter first name"<<endl;
                cin>>fname;
                cout<<"Enter last name"<<endl;
                cin>>lname;
                cout<<"Enter initial balance (Min rs."<<MIN_BALANCE<<"):";
                cin>>balance;
                if(balance < MIN_BALANCE) 
                {
                    cout<<"❌ Initial balance must be at least Rs."<<MIN_BALANCE<<endl;
                    break;
                }

                cout<<"Select Account Type:"<<endl;
                cout<<"1. Savings Account"<<endl;
                cout<<"2. Current Account"<<endl;
                cout<<"Enter choice: ";
                cin>>acc_type_choice;

                cout<<"Set 4-digit PIN: ";
                cin>>pin;

                if(pin.length()!=4)
                {
                    cout<<"❌ PIN must be exactly 4 digits!"<<endl;
                    break;  
                }
                acc=b.Open_Account(fname,lname,balance,pin,(AccountType)(acc_type_choice-1));
                cout<<"\n✅ Account created successfully!"<<endl;
                cout<<acc;
                break;

            case 2:
                cout<<"\n========DEPOSIT MONEY========"<<endl;
                cout<<"Enter account number: ";
                cin>>account_num;
                cout<<"Enter PIN: ";
                cin>>pin;
                cout<<"Enter amount to deposit: ";
                cin>>amount;

                if(!isValidAmount(amount))
                {
                    invalidAmount().message();
                    break;
                }
                try 
                {
                    acc=b.Deposit(account_num,amount,pin);
                    cout<<"\n✅ Amount deposited successfully!"<<endl;
                    cout<<acc;

                }catch(runtime &r){
                    r.message();
                }catch(invalidPIN &p){
                    p.message();
                }catch(Frozen &f){
                    f.message();
                }
                break;

            case 3:
                cout<<"\n=====WITHDRAW MONET====="<<endl;
                cout<<"Enter account number: ";
                cin>>account_num;
                cout<<"Enter PIN: ";
                cin>>pin;
                cout<<"Enter amount to withdrwa: ";
                cin>>amount;

                if(!isValidAmount(amount))
                {
                    invalidAmount().message();
                    break;
                }
                try 
                {
                    acc=b.Withdraw(account_num,amount,pin);
                    cout<<"\n✅ Amount withdrawn successfully!"<<endl;
                    cout<<acc;
                }catch(runtime &r){
                    r.message();
                }catch(insufficient &i){
                    i.message();
                }catch(invalidPIN &p){
                    p.message();
                }catch(Frozen &f)
                {
                    f.message();
                }
                break;

            case 4:
                cout<<"\n=====TRANSFER MONEY====="<<endl;
                cout<<"Enter account number: ";
                cin>>account_num;
                cout<<"Enter beneficiary account number: ";
                cin>>to_account;
                cout<<"Enter PIN: ";
                cin>>pin;
                cout<<"Enter amount to transfer: ";
                cin>>amount;
                if(!isValidAmount(amount))
                {
                    invalidAmount().message();
                    break;
                }
                try 
                {
                    b.Transfer(account_num,to_account,amount,pin);
                    cout<<"\n✅ Transfer completed successfully!"<<endl;
                }catch(runtime &r){
                    r.message();
                }catch(insufficient &i){
                    i.message();
                }catch(invalidPIN &p){
                    p.message();
                }catch(Frozen &f){
                    f.message();
                }
                break;

            case 5:
                cout<<"\n======BALANCE ENQUIRY======"<<endl;
                cout<<"Enter account number: ";
                cin>>account_num;
                cout<<"Enter PIN: ";
                cin>>pin;
                try 
                {
                    acc=b.BalanceEnquiry(account_num,pin);
                    cout << "\n✅ Balance for Account " << acc.get_Acc_no() << " is Rs." << acc.get_balance() << endl;
                }catch(runtime &r){
                    r.message();

                }catch(invalidPIN &p){
                    p.message();
                }
                break;


            case 6:
                cout<<"\n=====FREEZE ACCOUNT====="<<endl;
                cout<<"Enter account number: ";
                cin>>account_num;
                cout<<"Enter pin: ";
                cin>>pin;
                try 
                {
                    b.FreezeAccount(account_num,pin);
                }catch(invalidPIN &p){
                    p.message();
                }catch(runtime &r){
                    r.message();
                }
                break;

            case 7:
                cout<<"\n========UNFREEZE ACCOUNT========"<<endl;
                cout<<"Enter account number: ";
                cin>>account_num;
                cout<<"\nEnter PIN: ";
                cin>>pin;
                try 
                {
                    b.UnfreezeAccount(account_num,pin);
                }catch(invalidPIN &p){
                    p.message();
                }catch(runtime &r){
                    r.message();
                }
                break;

            case 8:
                cout<<"\n=====CHANGE PIN======"<<endl;
                cout<<"Enter account number: ";
                cin>>account_num;
                cout<<"Enter old PIN: ";
                cin>>old_pin;
                cout<<"Enter new PIN(4 digits): ";
                cin>>new_pin;
                try 
                {
                    b.ChangePIN(account_num,old_pin,new_pin);
                }catch(runtime &r){
                    r.message();
                }catch(invalidPIN &p){
                    p.message();
                }
                break;

            case 9:
                cout<<"\n=====SHOW ALL ACOUNTS====="<<endl;
                b.ShowAll();
                break;
            case 10:
                cout<<"\n=========TRANSACTION HISTORY==========="<<endl;
                cout<<"Enter account number: ";
                cin>>account_num;
                cout<<"Enter PIN: ";
                cin>>pin;
                try
                {
                    Account acc=b.BalanceEnquiry(account_num,pin);
                    acc.Show_Transactions();
                }catch(runtime &r){
                    r.message();
                }catch(invalidPIN &p){
                    p.message();
                }catch(Frozen &f){
                    f.message();
                }
                break;

            case 11:
            {
                cout<<"\n======ALL ACCOUNTS TRANSACTION HISTORY(ADMIN)======"<<endl;
                cout<<"Enter admin password: ";
                string admin_pass;
                cin>>admin_pass;
                b.ShowAllTransactions_Admin(admin_pass);
            }
                break;
            case 12:
                cout<<"\n======CLOSE AN ACCOUNT======\n";
                cout<<"Enter account number"<<endl;
                cin>>account_num;
                try 
                {
                    b.CloseAccount(account_num);
                }catch(runtime &r){
                    r.message();
                }
                break;
        }
    }while(choice !=0);
    return 0;

}