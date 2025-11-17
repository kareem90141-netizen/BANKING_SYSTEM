#include "Bank_header.hpp"

long Account::Next_Acc_number = 0;

void Account::setlastAccountnumber(long Acc_num)
{
    Next_Acc_number=Acc_num;
}
long Account::getlastAccountNumber()
{
    return Next_Acc_number;
}
Account::Account(string fname,string lname,double balance,string pin,AccountType type)
{
    Account::Next_Acc_number++;
    Acc_number=Next_Acc_number;
    first_name=fname;
    last_name=lname;
    this->balance=balance;
    this->pin=pin;
    this->acc_type=type;
    this->is_frozen=false;
    
}
Account Bank::BalanceEnquiry(long acc_num,string pin)
{
    auto itr=accounts.find(acc_num);
    if(itr!=accounts.end())
    {
        if(!itr->second.verifyPIN(pin))
        throw invalidPIN();

        return itr->second;
    }
    else
    {
        throw runtime();
    }
}
ofstream & operator<<(ofstream &ofs,Account &acc)
{
    ofs<<acc.Acc_number<<","<<acc.first_name<<","<<acc.last_name<<","
       <<acc.balance<<","<<acc.pin<<","<<acc.get_AccountType()<<","
       <<(acc.is_frozen?"Frozen":"Active")
       <<"\n";
    return ofs;
}
ifstream & operator>>(ifstream &ifs,Account &acc)
{
    string line;
    if(!getline(ifs,line))
    return ifs;

    stringstream ss(line);
    string temp,accNostr,balancestr,frozenstr;

    getline(ss,accNostr,',');
    getline(ss,acc.first_name,',');
    getline(ss,acc.last_name,',');
    getline(ss,balancestr,',');
    getline(ss,acc.pin,',');
    string typestr;
    getline(ss,typestr,',');
    getline(ss,frozenstr,',');

    acc.Acc_number=stol(accNostr);
    acc.balance=stod(balancestr);

    if(typestr=="SAVINGS")
       acc.acc_type=SAVINGS;
    else if(typestr=="CURRENT")
       acc.acc_type=CURRENT;

    acc.is_frozen=(frozenstr=="Frozen");
    return ifs;

}
ostream & operator<<(ostream &os,Account &acc)
{
    os<<"Account Number: "<<acc.Acc_number<<"\n";
    os<<"Name: "<<acc.first_name<<" "<<acc.last_name<<"\n";
    os<<"Account Type: "<<acc.get_AccountType()<<"\n";
    os<<"Balance: Rs."<<acc.balance<<"\n";
    os<<"Status: "<<(acc.is_frozen?"Frozen":"Active")<<"\n";
    return os;
}
void Bank::loadfromfile()
{
    ifstream infile("BANK.csv");
    if(!infile)
    return;

    string header;
    getline(infile,header);

    while(!infile.eof())
    {
        Account acc;
        infile>>acc;
        if(infile)
        {
            accounts[acc.get_Acc_no()]=acc;
        }
    }
    if(!accounts.empty())
          Account::setlastAccountnumber(accounts.rbegin()->first);

}
void Bank::savetofile()
{
    ofstream outfile;
    outfile.open("BANK.csv",ios::trunc);
    outfile<<"Acc_num,First_Name,Last_Name,Balance,Pin,Account_Type,Is_Frozen\n";
    for(auto &pair:accounts)
    {
        outfile<<pair.second;
    }
    outfile.close();
}
Account Bank::Open_Account(string fname,string lname,double balance,string pin,AccountType type)
{
    Account account(fname,lname,balance,pin,type);
    accounts.insert(pair<long,Account>(account.get_Acc_no(),account));
    savetofile();
    return account;
}

//================DEPOSIT MONEY=================
void Account::Deposit(double amount,string desc)
{
    if(is_frozen)
    {
        throw Frozen();
    }

    Transaction t;
    t.num=get_Acc_no();
    t.amount_befor = balance;
    balance+=amount;
    t.money=amount;
    t.amount_after=balance;
    t.type="Deposit";
    t.description=desc;
    history.push_back(t);

}
Account Bank::Deposit(long acc_num,double amount,string pin)
{
    auto itr=accounts.find(acc_num);
    if(itr!=accounts.end())
    {
        if(!itr->second.verifyPIN(pin))
        throw invalidPIN();

        itr->second.Deposit(amount);
        savetofile();
        return itr->second;
    }
    else
    {
        throw runtime();
    }
}

//===========WITHDRAW FUNCTION=============
void Account::Withdraw(double amount,string desc)
{
    if(is_frozen){
                throw Frozen();
    }

    if(balance-amount<MIN_BALANCE)
    {
        throw insufficient();
    }
    Transaction t;
    t.num=get_Acc_no();
    t.type="Withdraw";
    t.amount_befor=balance;
    balance-=amount;
    t.money=amount;
    t.amount_after=balance;
    t.description=desc;
    history.push_back(t);
}
Account Bank::Withdraw(long acc_num,double amount,string pin)
{
    auto itr=accounts.find(acc_num);
    if(itr!=accounts.end())
    {
        if(!itr->second.verifyPIN(pin))
        throw invalidPIN();

        itr->second.Withdraw(amount);
        savetofile();
        return itr->second;

    }
    else
    {
        throw runtime();
    }
}
//===================TRANSFERRING MONEY========================
void Account::Transfer(double amount,long to_acc)
{
    if(is_frozen)
    {
        throw Frozen();
    }
    Transaction t;
    t.num=get_Acc_no();
    t.type="Transfer";
    t.amount_befor=balance;
    balance -= amount;
    t.amount_after=balance;
    t.money=amount;
    stringstream ss;
    ss<<"Transfer to A/C "<<to_acc;
    t.description=ss.str();
    history.push_back(t);
}
void Bank::Transfer(long from_acc,long to_acc,double amount,string pin)
{
    auto from_itr=accounts.find(from_acc);
    auto to_itr=accounts.find(to_acc);
    if(from_itr==accounts.end() || to_itr==accounts.end())
        throw runtime();
    if(!from_itr->second.verifyPIN(pin))
        throw invalidPIN();

    from_itr->second.Transfer(amount,to_acc);
    to_itr->second.Deposit(amount,"Received from A/C "+to_string(from_acc));

    savetofile();
}

//============FREEZING ACCOUNT=================

void Bank::FreezeAccount(long acc_num,string pin)
{
    auto itr=accounts.find(acc_num);
    if(itr!=accounts.end())
    {
        if(!itr->second.verifyPIN(pin))
            throw invalidPIN();
        itr->second.FreezeAccount();
        savetofile();
        cout<<"✅ Account frozen successfully!"<<endl;

    }
    else
    {
        throw runtime();
    }
}
//================UNFREEZING ACCOUNT====================
void Bank::UnfreezeAccount(long acc_num,string pin)
{
    auto itr=accounts.find(acc_num);
    if(itr!=accounts.end())
    {
        if(!itr->second.verifyPIN(pin))
           throw invalidPIN();
        itr->second.UnfreezeAccount();
        savetofile();
        cout<<"✅ Account unfrozen successfully!"<<endl;
    }
    else
    {
        throw runtime();
    }
}


//===========================Changing the pin==============================
void Account::changePIN(string old_pin,string new_pin)
{
    if(pin==old_pin)
    {
        if(new_pin.length()==4)
        {
            pin=new_pin;
            cout<<"✅ PIN changed successfully!"<<endl;
        }
        else
        {
            cout<<"❌ New PIN must be 4 digits!"<<endl;
        }
    }
    else
    {
        throw invalidPIN();
    }
}
void Bank::ChangePIN(long acc_num,string old_pin,string new_pin)
{
    auto itr=accounts.find(acc_num);
    if(itr!=accounts.end())
    {
        itr->second.changePIN(old_pin,new_pin);
        savetofile();
    }
    else
    {
        throw runtime();
    }
}
//===========DISPLAYING ALL ACCOUNTS======
void Bank::ShowAll()
{
    if(accounts.empty())
    {
        cout<<"No accounts in the bank yet"<<endl;
        return;
    }
    for(auto &pair:accounts)
    {
        cout<<pair.second<<endl;
        cout<<"--------------------------------\n";
    }
}
//===========SHOW TRANSACTIONS====================
void Account::Show_Transactions()
{
    if(history.empty())
    {
        cout << "No transactions as of now.\n";
        return;
    }
    cout << "Transaction History for Account " << Acc_number << ":\n";
    cout << left
         << setw(6) << "S.No"
         << setw(12) << "Type"
         << setw(12) << "Amount"
         << setw(12) << "Before"
         << setw(12) << "After"
         << setw(20) << "Description"
         << "\n";

    cout << string(74, '-') << "\n";
    for(size_t i = 0; i < history.size(); i++)
    {
        Transaction &t = history[i];

        cout << left
             << setw(6)  << i+1
             << setw(12) << t.type
             << setw(12) << t.money
             << setw(12) << t.amount_befor
             << setw(12) << t.amount_after
             << setw(20) << t.description
             << "\n";
    }

    cout << string(74, '-') << "\n";
}

void Bank::ShowAllTransactions_Admin(string admin_password)
{
    const string correct_password="admin1887";
    if(admin_password!=correct_password)
    {
        cout << "❌ Invalid admin password! Access denied.\n";
        return;
    }
    if(accounts.empty())
    {
        cout<<"No accounts in bank yet"<<endl;
        return;
    }
    cout<<"\n===========ALL ACCOUNTS TRANSACTION HISTORY==========\n";
    for(auto &pair:accounts)
    {
        Account &acc=pair.second;
        cout<<"\nAccount Number: "<<acc.get_Acc_no()
            <<" | Name: "<<acc.get_Firstname()<<" "<<acc.get_Lastname()
            <<" | Balance: Rs."<<acc.get_balance()
            <<" | Status: "<<(acc.get_FreezeStatus()?"Frozen":"Active")<<"\n";
            acc.Show_Transactions();
            cout<<"------------------------------------------------------------------\n";

    }
}
void Bank::CloseAccount(long acc_num)
{
    auto itr=accounts.find(acc_num);
    if(itr!=accounts.end())
    {
        accounts.erase(itr);
        savetofile();
        cout << "✅ Account closed successfully!" << endl;
    }
    else
    {
        throw runtime();
    }
}
Bank::Bank()
{
    loadfromfile();
}

