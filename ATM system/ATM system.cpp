#include <iostream>
#include<string>
#include<fstream>
#include<vector>
#include<iomanip>
#include <cctype>

using namespace std;

const string ClientsFileName = "ClientsData.txt";


void ShowMainMenue();
void LogIn();
void ShowQuickWhithdrawScreen();
void ShowNormalWithDrawScreen(); 
void ShowDepositScreen();

enum enMainMenueOption{enQuickWithdraw=1, enNormalWithdraw=2,enDeposit=3,enCeckBalance=4,enChangePassword=5,enlogout=6};



struct stClient
{
    string AccountNumber;
    string Name;
    string PinCode;
    string Phone;
    double AccountBalance;
    bool MarkForDelete = false;
};

stClient CurrentClient;


vector<string> SplitString(string Line, string Delim)
{
    vector<string> vString;
    short pos = 0;
    string sWord;

    while ((pos = Line.find(Delim)) != std::string::npos)
    {
        sWord = Line.substr(0, pos);
        if (sWord != "")
        {
            vString.push_back(sWord);
        }
        Line.erase(0, pos + Delim.length());
    }

    if (Line != "")
    {
        vString.push_back(Line);
    }

    return vString;
}

string ConvertRecordToLine(stClient Client, string Seperetor = "#//#")
{
    string stLine = "";
    stLine += Client.AccountNumber + Seperetor;
    stLine += Client.PinCode + Seperetor;
    stLine += Client.Name + Seperetor;
    stLine += Client.Phone + Seperetor;
    stLine += to_string(Client.AccountBalance);

    return stLine;
}

stClient ConvertLineToRecord(string Line, string Seperetor = "#//#")
{
    vector<string> vClient;
    vClient = SplitString(Line, Seperetor);

    stClient Client;

    Client.AccountNumber = vClient[0];
    Client.PinCode = vClient[1];
    Client.Name = vClient[2];
    Client.Phone = vClient[3];
    Client.AccountBalance = stod(vClient[4]);

    return Client;
}

vector<stClient> LoadClientDataFromFile(string ClientsFileName)
{
    fstream MyFile;
    vector<stClient> vClient;
    MyFile.open(ClientsFileName, ios::in);



    if (MyFile.is_open())
    {
        stClient Client;
        string Line;

        while (getline(MyFile, Line))
        {
            Client = ConvertLineToRecord(Line);
            vClient.push_back(Client);

        }

        MyFile.close();
    }

    return vClient;
}

bool FindClientByAccountNumberAndPin(string AccountNumber, string PinCode, stClient& Client)
{
    vector<stClient> vClient = LoadClientDataFromFile(ClientsFileName);

    for (stClient& C : vClient)
    {
        if (C.AccountNumber == AccountNumber && C.PinCode == PinCode)
        {
            Client = C;

            return true;
        }
    }
    return false;

}

vector<stClient> SaveClientDataToFile(string ClientFileName, vector<stClient>& vClient)
{

    fstream MyFile;

    MyFile.open(ClientFileName, ios::out);
    string Line;

    if (MyFile.is_open())
    {
        for (stClient& C : vClient)
        {
            if (C.MarkForDelete == false)
            {
                Line = ConvertRecordToLine(C);
                MyFile << Line << endl;
            }
        }
        MyFile.close();
    }
    return vClient;
}

bool DepositBalanceToClientByAccountNumber(string AccountNumber, double Amount, vector <stClient>& vClient)
{
    char Answer = 'n';

    cout << "\n\nAre you sure you want perfrom this transaction? y/n ? ";
    cin >> Answer;
    if (Answer == 'y' || Answer == 'Y')
    {

        for (stClient& C : vClient)
        {
            if (C.AccountNumber == AccountNumber)
            {
                C.AccountBalance += Amount;
                SaveClientDataToFile(ClientsFileName, vClient);
                cout << "\n\nDone Successfully. New balance is: " << C.AccountBalance;

                return true;
            }

        }


        return false;
    }

}

short ReadQuickWithdrawOption()
{
    short Choice = 0;
    while (Choice < 1 || Choice>9)
    {
        cout << "Choose what to withdraw from [1] to [9] ? ";
        cin >> Choice;
    }


    return Choice;
}

short getQuickWithDrawAmount(short QuickWithDrawOption)
{
    switch (QuickWithDrawOption)
    {
    case 1:
        return  20;
    case 2:
        return 50;
    case 3:
        return 100;
    case 4:
        return 200;
    case 5:
        return 400;
    case 6:
        return 600;
    case 7:
        return 800;
    case 8:
        return 1000;
    default:
        return 0;

    }

}

void PerfromQuickWithdrawOption(short QuickWithDrawOption)
{


    if (QuickWithDrawOption == 9)
        return;

    short WithDrawBalance = getQuickWithDrawAmount(QuickWithDrawOption);

    if (WithDrawBalance > CurrentClient.AccountBalance)
    {
        cout << "\nThe amount exceeds your balance, make another choice.\n";
        cout << "Press Anykey to continue...";
        system("pause>0");
        ShowQuickWhithdrawScreen();
        return;
    }

    vector <stClient> vClient = LoadClientDataFromFile(ClientsFileName);
    DepositBalanceToClientByAccountNumber(CurrentClient.AccountNumber, WithDrawBalance * -1, vClient);

    CurrentClient.AccountBalance -= WithDrawBalance;


}

double ReadDepositAmount()
{
    double Amount;
    cout << "\nEnter a positive Deposit Amount? ";

    cin >> Amount;
    while (Amount <= 0)
    {
        cout << "\nEnter a positive Deposit Amount? ";
        cin >> Amount;
    }
    return Amount;
}

void PerformDeposit()
{
    char Answer = 'n';
    stClient Client;
    double DepositAmount = ReadDepositAmount();

    vector <stClient> vClient = LoadClientDataFromFile(ClientsFileName);
    DepositBalanceToClientByAccountNumber(CurrentClient.AccountNumber, DepositAmount, vClient);

    CurrentClient.AccountBalance += DepositAmount;

}

void ShowDepositScreen()
{

    cout << "\n===========================================\n";
    cout << "\t\tDeposit Screen\n";
    cout << "===========================================\n";

    PerformDeposit();
}

void ShowCheckBalanceScreen()
{
    cout << "===========================================\n";
    cout << "\t\tCheck Balance Screen\n";
    cout << "===========================================\n";
    cout << "Your Balance is " << CurrentClient.AccountBalance << "\n";

}

int ReadWithDrawAmont()
{
    int Amount;
    cout << "\nEnter an amount multiple of 5's ? ";

    cin >> Amount;

    while (Amount % 5 != 0)
    {
        cout << "\nEnter an amount multiple of 5's ? ";
        cin >> Amount;
    }
    return Amount;
}

void PerformNormalWhithdraw()
{
    int WithdrawAmount = ReadWithDrawAmont();


    if (WithdrawAmount > CurrentClient.AccountBalance)
    {
        cout << "\nThe amount exceeds your balance, make another choice.\n";
        cout << "Press Anykey to continue...";
        system("pause>0");
        ShowNormalWithDrawScreen();
        return;
    }

    vector <stClient> vClient = LoadClientDataFromFile(ClientsFileName);

    DepositBalanceToClientByAccountNumber(CurrentClient.AccountNumber, WithdrawAmount * -1, vClient);
    CurrentClient.AccountBalance -= WithdrawAmount;


}

void ShowNormalWithDrawScreen()
{
    system("cls");
    cout << "===========================================\n";
    cout << "\t\tNormal Withdraw Screen\n";
    cout << "===========================================\n";
    PerformNormalWhithdraw();
}

void ShowQuickWhithdrawScreen()
{

    system("cls");
    cout << "===========================================\n";
    cout << "\t\tQuick Whithdraw\n";
    cout << "===========================================\n";
    cout << "\t [1] 20\t\t\t[2] 50\n";
    cout << "\t [3] 100\t\t[4] 200\n";
    cout << "\t [5] 400\t\t[6] 600\n";
    cout << "\t [7] 800\t\t[8] 1000\n";
    cout << "\t [9] Exit\n";
    cout << "===========================================\n";

    cout << "\nYour Balance is " << CurrentClient.AccountBalance<<"\n";

    short Option = ReadQuickWithdrawOption();


    PerfromQuickWithdrawOption(Option);


}

string ReadPinCode(string Massege)
{
    string PinCode;
    cout <<Massege;
    cin >> PinCode;

    return PinCode;
}


void ChangePin()
{
    string currentPin = "";


    cout << "Enter current PIN code: ";
    cin >> currentPin;

    while (currentPin != CurrentClient.PinCode)
    {
        cout << "\nWrong PIN code. Try again: ";
        cin >> currentPin;
    }

    string NewPin = ReadPinCode("\nEnter new PIN code: ");
    string ConfirmPin = ReadPinCode("Re-enter new PIN code to confirm: ");

    while (NewPin != ConfirmPin)
    {
        cout << "\nPINs do not match. Please try again.\n";
        NewPin = ReadPinCode("\nEnter new PIN code: ");
        ConfirmPin = ReadPinCode("Re-enter new PIN code to confirm: ");

    }
        CurrentClient.PinCode = NewPin;

        vector<stClient> vClient = LoadClientDataFromFile(ClientsFileName);

        for (stClient& C : vClient)
        {
            if (C.AccountNumber == CurrentClient.AccountNumber)
            {
                C.PinCode = CurrentClient.PinCode;
                break;
            }
        }
        SaveClientDataToFile(ClientsFileName, vClient);

        cout << "\nPassword changed successfully!";
    
}



void ShowChangePasswordScreen()
{
    system("cls");
    cout << "\n===========================================\n";
    cout << "\t\tChange PIN\n";
    cout << "===========================================\n";
    ChangePin();
}

void GoBackToMainMenue()
{
    cout << "\n\nPress any key to go back to main Menue...";
    system("pause>0");
    ShowMainMenue();
}

short ReadMainMenueOption()
{
    short Choice = 0;
    cout << "Choose what do you want to do ? [1 to 6] ? ";
    cin >> Choice;

    return Choice;
}

void PerformMainMenueOption(enMainMenueOption MainMenueOption)
{
    switch (MainMenueOption)
    {

    case enMainMenueOption::enCeckBalance:
    {
        system("cls");
        ShowCheckBalanceScreen();
        GoBackToMainMenue();
        break;
    }

    case enMainMenueOption::enDeposit:
    {
        system("cls");
        ShowDepositScreen();
        GoBackToMainMenue();
        break;
    }

    case enMainMenueOption::enNormalWithdraw:
    {
        system("cls");
        ShowNormalWithDrawScreen();
        GoBackToMainMenue();
        break;
    }

    case enMainMenueOption::enQuickWithdraw:
    {
        system("cls");

        ShowQuickWhithdrawScreen();
        GoBackToMainMenue();
        break;
    }

    case enMainMenueOption::enChangePassword:
    {
        system("cls");

        ShowChangePasswordScreen();
        GoBackToMainMenue();
        break;
    }


    case enMainMenueOption::enlogout:
    {
        system("cls");
        LogIn();

        break;

    }
    }


}

void ShowMainMenue()
{
    system("cls");
    cout << "===========================================\n";
    cout << "\t\tATM Main Menue Screen\n";
    cout << "===========================================\n";
    cout << "\t[1] Quick Withdraw.\n";
    cout << "\t[2] Normal Withdraw.\n";
    cout << "\t[3] Deposit.\n";
    cout << "\t[4] Check Balance.\n";
    cout << "\t[5] Change Password.\n";
    cout << "\t[6] Logout.\n";
    cout << "===========================================\n";

    PerformMainMenueOption(enMainMenueOption(ReadMainMenueOption()));
}

bool LoadClientInfo(string AccountNumber, string pincode)
{

    if (FindClientByAccountNumberAndPin(AccountNumber, pincode, CurrentClient))
        return true;
    else
        return false;
}

string ReadAccountNumber()
{
    string AccountNumber = "";
    cout << "\nEnter Account Number ? ";
    cin >> AccountNumber;
    return AccountNumber;
}


void LogIn()
{
    string AccountNumber, pincode;
    bool loginFaild = false;

    do
    {
        system("cls");

        cout << "\n===========================================\n";
        cout << "\t\tLogin Screen\n";
        cout << "===========================================\n";


        if (loginFaild)
        {
            cout << "\nInvalid AccountNumber/pincode! Try again.\n";

        }

        AccountNumber = ReadAccountNumber();
        pincode = ReadPinCode("Enter Pin ? ");

        loginFaild = !LoadClientInfo(AccountNumber, pincode);



    } while (loginFaild);

    ShowMainMenue();
}




int main()
{

    LogIn();

    system("pause>0");

    return 0;
}


