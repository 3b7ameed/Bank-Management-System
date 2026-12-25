#include <iostream>
#include <string>
#include <fstream>
#include <vector>
#include <iomanip>

using namespace std;                    // Bank Project

// Files ...
const string ClientsFileName = "Clients.txt";
const string UsersFileName = "Users.txt";

// Enums ...
enum enMainMenueOptions
{
    eClienstsList = 1, eAddNewClient = 2,
    eDeleteClient = 3, eUpdateClient = 4,
    eFindClient = 5, eTransactions = 6,
    eManageUser = 7, eLogout = 8
};
enum enTransactionsMenueOptions
{
    eDeposit = 1, eWithdraw = 2,
    eTotalBalance = 3, eMainMenue = 4
};
enum enManageUsersMenueOptions
{
    eUsersList = 1, eAddNewUser = 2,
    eDeleteUser = 3, eUpdateUser = 4,
    eFindUser = 5, eMainMenue2 = 6
};
enum enMainMenuePermissions
{
    pAll = -1,          pClientList = 1,
    pAddNewClient = 2,  pDeleteClient = 4,
    pUpdateClient = 8,  pFindClient = 16,
    pTransactions = 32, pManageUsers = 64
};

// Structions ...
struct stClient
{
    string AccountNumber;
    string PinCode;
    string Name;
    string Phone;
    double AccountBalance = 0.00;
    bool MarkForDelete = false;
};
struct stUser
{
    string Username;
    string Password;
    enMainMenuePermissions Permissions = (enMainMenuePermissions) 0;
    bool MarkForDelete = false;
};

stUser CurrentUser;

// Declarations ...
void ShowTransactionsMenue();
void ShowManageUsersMenue();
void ShowMainMenue();
void Login();


// Files Actions ...
vector<string> SplitDataLine(string DataLine, const string& Separator)
{
    vector<string> vWords;
    string Word;
    size_t pos;

    while ((pos = DataLine.find(Separator)) != string::npos)
    {
        Word = DataLine.substr(0, pos);

        if (Word != "")
            vWords.push_back(Word);

        DataLine.erase(0, pos + Separator.length());
    }

    if (DataLine != "")
        vWords.push_back(DataLine);

    return vWords;
}

stClient ConvertDataLineToClientRecord(const string& DataLine, const string& Separator = "/##/")
{
    stClient Client;
    vector<string> vClientData = SplitDataLine(DataLine, Separator);

    Client.AccountNumber = vClientData[0];
    Client.PinCode = vClientData[1];
    Client.Name = vClientData[2];
    Client.Phone = vClientData[3];
    Client.AccountBalance = stod(vClientData[4]);

    return Client;
}

stUser ConvertDataLineToUserRecord(const string& DataLine, const string& Separator = "/##/")
{
    stUser User;
    vector<string> vUser = SplitDataLine(DataLine, Separator);

    User.Username = vUser[0];
    User.Password = vUser[1];
    User.Permissions = (enMainMenuePermissions)stoi(vUser[2]);

    return User;
}

vector<stClient> LoadClientsDataFromFile(const string& FileName)
{
    vector<stClient> vClients;
    ifstream MyFile(FileName);

    if (MyFile.is_open())
    {
        string DataLine;
        stClient Client;

        while (getline(MyFile, DataLine))
        {
            Client = ConvertDataLineToClientRecord(DataLine);
            vClients.push_back(Client);
        }

        MyFile.close();
    }

    return vClients;
}

vector<stUser> LoadUsersDataFromFile(const string& FileName)
{
    vector<stUser> vUsers;

    ifstream MyFile(FileName);

    if (MyFile.is_open())
    {
        string DataLine;
        stUser User;

        while (getline(MyFile, DataLine))
        {
            User = ConvertDataLineToUserRecord(DataLine);
            vUsers.push_back(User);
        }

        MyFile.close();
    }

    return vUsers;
}

string ConvertRecordToDataLine(const stClient& Client, const string& Separator = "/##/")
{
    return
        Client.AccountNumber + Separator +
        Client.PinCode + Separator +
        Client.Name + Separator +
        Client.Phone + Separator +
        to_string(Client.AccountBalance);
}

string ConvertRecordToDataLine(const stUser& User, const string& Separator = "/##/")
{
    return
        User.Username + Separator +
        User.Password + Separator +
        to_string(User.Permissions);
}

bool SaveClientsDataToFile(const vector<stClient>& vClients, const string& FileName)
{
    ofstream MyFile(FileName);

    if (MyFile.is_open())
    {
        string DataLine;

        for (const stClient& Client : vClients)
        {
            if (!Client.MarkForDelete)
            {
                DataLine = ConvertRecordToDataLine(Client);
                MyFile << DataLine << "\n";
            }
        }
    }

    MyFile.close();
    return MyFile.good();
}

bool SaveUsersDataToFile(const vector<stUser>& vUsers, const string& FileName)
{
    ofstream MyFile(FileName);

    if (MyFile.is_open())
    {
        string DataLine;

        for (const stUser& User : vUsers)
        {
            if (!User.MarkForDelete)
            {
                DataLine = ConvertRecordToDataLine(User);
                MyFile << DataLine << "\n";
            }
        }
    }

    MyFile.close();
    return MyFile.good();
}

void AddDataLineToFile(const string& DataLine, const string& FileName)
{
    ofstream MyFile(FileName, ios::out | ios::app);

    if (MyFile.is_open())
    {
        MyFile << DataLine << "\n";

        MyFile.close();
    }
}


// Public Functions ...
string ReadClientAccountNumber()
{
    string AccountNumber;

    cout << "\nEnter Account Number: ";
    cin >> AccountNumber;

    return AccountNumber;
}

string ReadUsername()
{
    string Username;

    cout << "\nEnter Username: ";
    getline(cin >> ws, Username);

    return Username;
}

bool FindClientByAccountNumber(const string& AccNumToSearch, const vector<stClient>& vClients, stClient& Client)
{
    for (const stClient& C : vClients)
    {
        if (C.AccountNumber == AccNumToSearch)
        {
            Client = C;
            return true;
        }
    }

    return false;
}

bool FindUserByUsername(const string& UsernameToSearch, const vector<stUser>& vUsers, stUser& User)
{
    for (const stUser& U : vUsers)
    {
        if (U.Username == UsernameToSearch)
        {
            User = U;
            return true;
        }
    }

    return false;
}

bool FindUserByUsernameAndPassword(const string& Username, const string& Password, stUser& User)
{
    vector<stUser> vUsers = LoadUsersDataFromFile(UsersFileName);

    for (const stUser& U : vUsers)
    {
        if (U.Username == Username && U.Password == Password)
        {
            User = U;
            return true;
        }
    }

    return false;
}

void PrintClientCard(const stClient& Client)
{
    cout << "\nThe following are the client details:";
    cout << "\n_____________________________________\n";
    cout << "\n Account Number : " << Client.AccountNumber;
    cout << "\n PIN Code       : " << Client.PinCode;
    cout << "\n Name           : " << Client.Name;
    cout << "\n Phone          : " << Client.Phone;
    cout << "\n Account Balance: " << Client.AccountBalance;
    cout << "\n_____________________________________\n";
}

void PrintUserCard(const stUser& User)
{
    cout << "\nThe following are the User details:";
    cout << "\n___________________________________\n";
    cout << "\n Username  : " << User.Username;
    cout << "\n Password  : " << User.Password;
    cout << "\n Permission: " << User.Permissions;
    cout << "\n___________________________________\n";
}

bool CheckAccessPermission(const enMainMenuePermissions& Permissions)
{
    if (CurrentUser.Permissions == enMainMenuePermissions::pAll)
        return true;

    if ((Permissions & CurrentUser.Permissions) == Permissions)
        return true;

    return false;
}

void DisplayHeaderScreen(string ScreenName)
{
    cout << "-------------------------------------\n";
    cout << left << setw(35) << ScreenName;
    cout << "\n-------------------------------------\n";
}

void ShowAccessDeniedScreen()
{
    system("cls");

    cout << "-------------------------------------\n";
    cout << "Access Denied!\n"
        << "You Don\'t Have Permission To Do This.\n"
        << "Please Contact Your Admin.";
    cout << "\n-------------------------------------\n";
}

void GoBackToMainMenue()
{
    cout << "\n\nPress any key to go back Main Menue ...";
    system("pause>0");
    ShowMainMenue();
}


//Transactions ...
bool DepositBalanceToClientByAccountNumber(const string& AccNumToDeposit, const double& DepositAmount, vector<stClient>& vClients)
{

    for (stClient& Client : vClients)
    {
        if (Client.AccountNumber == AccNumToDeposit)
        {
            Client.AccountBalance += DepositAmount;

            SaveClientsDataToFile(vClients, ClientsFileName);
            cout << "\nDone successfully.  New balance is: " << Client.AccountBalance;
            return true;
        }
    }

    return false;
}

void ShowDepositScreen()
{
    DisplayHeaderScreen("\t    Deposit Screen");
    stClient Client;

    vector<stClient> vClients = LoadClientsDataFromFile(ClientsFileName);
    string AccNumToDeposit = ReadClientAccountNumber();

    while (!FindClientByAccountNumber(AccNumToDeposit, vClients, Client))
    {
        cout << "\nClient with Account Number (" << AccNumToDeposit << ") is Not Found!\n\n";
        AccNumToDeposit = ReadClientAccountNumber();
    }

    PrintClientCard(Client);

    double DepositAmount = 0;
    char Answer = 'N';

    cout << "\nPlease enter deposit amount: ";
    cin >> DepositAmount;

    cout << "\nAre you sure you want to perform this trasaction? (Y/N): ";
    cin >> Answer;

    if (Answer == 'Y' || Answer == 'y')
        DepositBalanceToClientByAccountNumber(AccNumToDeposit, DepositAmount, vClients);
}

void ShowWithdrawScreen()
{
    DisplayHeaderScreen("\t    Withdraw Screen");
    stClient Client;

    vector<stClient> vClients = LoadClientsDataFromFile(ClientsFileName);
    string AccNumToWithdraw = ReadClientAccountNumber();

    while (!FindClientByAccountNumber(AccNumToWithdraw, vClients, Client))
    {
        cout << "\nClient with Account Number (" << AccNumToWithdraw << ") is Not Found!\n\n";
        AccNumToWithdraw = ReadClientAccountNumber();
    }

    PrintClientCard(Client);

    double WithdrawAmount = 0;
    char Answer = 'N';

    cout << "\nPlease enter withdraw amount: ";
    cin >> WithdrawAmount;

    while (WithdrawAmount > Client.AccountBalance)
    {
        cout << "\nAmount exceeds the balance, you can withdraw up to " << Client.AccountBalance;
        cout << "\nPlease enter another amount: ";
        cin >> WithdrawAmount;
    }

    cout << "\nAre you sure you want to perform this trasaction? (Y/N): ";
    cin >> Answer;

    if (Answer == 'Y' || Answer == 'y')
        DepositBalanceToClientByAccountNumber(AccNumToWithdraw, (WithdrawAmount * -1), vClients);
}

void PrintBalanceLineFromClientRecord(const stClient& Client)
{
    cout << "| " << setw(15) << Client.AccountNumber;
    cout << "| " << setw(40) << Client.Name;
    cout << "| " << setw(15) << Client.AccountBalance << "|\n";
}

void ShowTotalBalancesScreen()
{
    vector<stClient> vClients = LoadClientsDataFromFile(ClientsFileName);
    double TotalBalance = 0;

    cout << "\n\t\t\tBalances List For (" << vClients.size() << ") Client(s).\n";

    cout << "________________________________________"
        << "_____________________________________\n\n";
    cout << "| " << left << setw(15) << "Account Number";
    cout << "| " << left << setw(40) << "Client Name";
    cout << "| " << left << setw(15) << "Balance" << "|\n";
    cout << "________________________________________"
        << "_____________________________________\n\n";

    if (vClients.size() == 0)
        cout << "|\t\t" << left << setw(60) << "No Clients Available In The System!" << "|\n";
    else
    {
        for (stClient& Client : vClients)
        {
            PrintBalanceLineFromClientRecord(Client);
            TotalBalance += Client.AccountBalance;
        }
    }

    cout << "________________________________________"
        << "_____________________________________\n\n";

    cout << "\t\t\t Total Balance = " << TotalBalance;
}

void GoBackToTransactionsMenue()
{
    cout << "\n\nPress any key to go back Transactions Menue...";
    system("pause>0");
    ShowTransactionsMenue();
}

short ReadTransactionsMenueOption()
{
    short Choice;

    cout << "\nChoose what do you want to do? [1:4]: ";
    cin >> Choice;

    return Choice;
}

void PerformTransactionsMenueOption(const enTransactionsMenueOptions& TransactionsMenueOption)
{
    switch (TransactionsMenueOption)
    {
    case enTransactionsMenueOptions::eDeposit:
        system("cls");
        ShowDepositScreen();
        GoBackToTransactionsMenue();
        break;

    case enTransactionsMenueOptions::eWithdraw:
        system("cls");
        ShowWithdrawScreen();
        GoBackToTransactionsMenue();
        break;

    case enTransactionsMenueOptions::eTotalBalance:
        system("cls");
        ShowTotalBalancesScreen();
        GoBackToTransactionsMenue();
        break;

    case enTransactionsMenueOptions::eMainMenue:
        ShowMainMenue();
        break;
    }
}

void ShowTransactionsMenue()
{

    if (!CheckAccessPermission(enMainMenuePermissions::pTransactions))
    {
        ShowAccessDeniedScreen();
        GoBackToMainMenue();
        return;
    }

    system("cls");

    cout << "=========================================\n";
    cout << setw(45) << left << "\tTransactions Menue Screen";
    cout << "\n=========================================\n";
    cout << setw(45) << left << "\t[1] Deposit."        << "\n";
    cout << setw(45) << left << "\t[2] Withdraw."       << "\n";
    cout << setw(45) << left << "\t[3] Total Balance."  << "\n";
    cout << setw(45) << left << "\t[4] Main Menue."     << "\n";
    cout << "=========================================";

    PerformTransactionsMenueOption((enTransactionsMenueOptions)ReadTransactionsMenueOption());
}


// Manage Users ...
void PrintUserRecord(const stUser& User)
{
    cout << "| " << setw(15) << left << User.Username;
    cout << "| " << setw(15) << left << User.Password;
    cout << "| " << setw(15) << left << User.Permissions << "|\n";
}

void ShowAllUsersScreen()
{
    vector <stUser> vUsers = LoadUsersDataFromFile(UsersFileName);

    cout << "\n\t\t\t\t List of (" << vUsers.size() << ") User(s).\n";
    cout << "________________________________________________"
        << "____________________________________________\n\n";
    cout << "| " << left << setw(15) << "User Name";
    cout << "| " << left << setw(15) << "Password";
    cout << "| " << left << setw(15) << "Permissions" << "|\n";
    cout << "________________________________________________"
        << "____________________________________________\n\n";

    if (vUsers.size() == 0)
        cout << "|\t\t\t\t" << left << setw(85) << "No Users Available In The System!" << "|\n";

    for (const stUser& User : vUsers)
        PrintUserRecord(User);

    cout << "________________________________________________"
        << "____________________________________________\n";
}

bool UserExistsByUserName(const string& UsernameToAdd, const string& FileName)
{
    vector<stUser> vUsers;
    ifstream MyFile(FileName);

    if (MyFile.is_open())
    {
        stUser User;
        string DataLine;

        while (getline(MyFile, DataLine))
        {
            User = ConvertDataLineToUserRecord(DataLine);

            if (User.Username == UsernameToAdd)
            {
                MyFile.close();
                return true;
            }
        }

        MyFile.close();
    }

    return false;
}

enMainMenuePermissions ReadPermissionToSet()
{
    char Answer = 'N';

    cout << "Give Full Access? (Y/N): ";
    cin >> Answer;

    if (toupper(Answer) == 'Y')
        return enMainMenuePermissions::pAll;

    else
    {
        short Permissions = 0;
        cout << "\nDo you want to give access to:\n\n";

        cout << "Show Client List? (Y/N): ";
        cin >> Answer;
        if (toupper(Answer) == 'Y')
            Permissions += (short)enMainMenuePermissions::pClientList;

        cout << "Add New Client?   (Y/N): ";
        cin >> Answer;
        if (toupper(Answer) == 'Y')
            Permissions += (short)enMainMenuePermissions::pAddNewClient;

        cout << "Delete Client?    (Y/N): ";
        cin >> Answer;
        if (toupper(Answer) == 'Y')
            Permissions += (short)enMainMenuePermissions::pDeleteClient;

        cout << "Update Client?    (Y/N): ";
        cin >> Answer;
        if (toupper(Answer) == 'Y')
            Permissions += (short)enMainMenuePermissions::pUpdateClient;

        cout << "Find Client?      (Y/N): ";
        cin >> Answer;
        if (toupper(Answer) == 'Y')
            Permissions += (short)enMainMenuePermissions::pFindClient;

        cout << "Transactions?     (Y/N): ";
        cin >> Answer;
        if (toupper(Answer) == 'Y')
            Permissions += (short)enMainMenuePermissions::pTransactions;

        cout << "Manage Users?     (Y/N): ";
        cin >> Answer;
        if (toupper(Answer) == 'Y')
            Permissions += (short)enMainMenuePermissions::pManageUsers;

        return (enMainMenuePermissions)Permissions;
    }
}

stUser ReadNewUser()
{
    stUser User;

    cout << "\nEnter Username: ";
    getline(cin >> ws, User.Username);

    while (UserExistsByUserName(User.Username, UsersFileName))
    {
        cout << "User (" << User.Username << ") already exists.";

        cout << "\n\nEnter another Username: ";
        getline(cin, User.Username);
    }

    cout << "Enter Password: ";
    getline(cin, User.Password);

    User.Permissions = ReadPermissionToSet();

    return User;
}

void AddNewUser()
{
    stUser User = ReadNewUser();
    AddDataLineToFile(ConvertRecordToDataLine(User), UsersFileName);
}

void AddNewUsers()
{
    char AddMore = 'N';

    do
    {
        cout << "Adding New User:\n";

        AddNewUser();

        cout << "\nUser Added Successfully ...";
        cout << "\n\nDo you want to add more Users? (Y/N): ";
        cin >> AddMore;
        cout << "\n-------------------------------------\n";

    } while (toupper(AddMore) == 'Y');
}

void ShowAddNewUsersScreen()
{
    DisplayHeaderScreen("\t  Add New User Screen");
    AddNewUsers();
}

bool MarkUserForDeleteByUsername(const string& UserNameToDelete, vector<stUser>& vUsers)
{

    for (stUser& User : vUsers)
    {
        if (User.Username == UserNameToDelete)
        {
            User.MarkForDelete = true;
            return true;
        }
    }

    return false;
}

bool DeleteUserByUsername(const string& UserNameToDelete, vector<stUser>& vUsers)
{
    stUser User;
    char Answer = 'N';

    if (FindUserByUsername(UserNameToDelete, vUsers, User))
    {
        PrintUserCard(User);

        cout << "\n\nAre you sure you want to delete this User? (Y/N): ";
        cin >> Answer;

        if (toupper(Answer) == 'Y')
        {
            MarkUserForDeleteByUsername(UserNameToDelete, vUsers);
            SaveUsersDataToFile(vUsers, UsersFileName);

            vUsers = LoadUsersDataFromFile(UsersFileName);
            cout << "\nUser Deleted Successfully ...";
            return true;
        }
    }
    else
    {
        cout << "\nUser (" << UserNameToDelete << ") is Not Found!";
        return false;
    }
}

void ShowDeleteUsersScreen()
{
    DisplayHeaderScreen("\t  Delete User Screen");

    vector<stUser> vUsers = LoadUsersDataFromFile(UsersFileName);
    string UsernameToDelete = ReadUsername();

    if (UsernameToDelete != "Admin")
        DeleteUserByUsername(UsernameToDelete, vUsers);
    else
        cout << "\nYou Cannot Delete This User!";
}

stUser ChangeUserRecord(const string& UsernameToUpdate)
{
    stUser User;
    User.Username = UsernameToUpdate;

    cout << "\nEnter Password: ";
    getline(cin >> ws, User.Password);

    if (UsernameToUpdate == "Admin")
    {
        cout << "\"Admin\" Have Access To All Permissions\n";
        User.Permissions = enMainMenuePermissions::pAll;

        return User;
    }

    User.Permissions = ReadPermissionToSet();

    return User;
}

bool UpdateUserByUsername(const string& UsernameToUpdate, vector<stUser>& vUsers)
{
    stUser User;
    char Answer = 'N';

    if (FindUserByUsername(UsernameToUpdate, vUsers, User))
    {
        PrintUserCard(User);

        cout << "\n\nAre you sure you want to update this user? (Y/N): ";
        cin >> Answer;

        if (toupper(Answer) == 'Y')
        {
            for (stUser& U : vUsers)
            {
                if (U.Username == UsernameToUpdate)
                {
                    U = ChangeUserRecord(UsernameToUpdate);
                    break;
                }
            }

            SaveUsersDataToFile(vUsers, UsersFileName);
            cout << "\nUser Updated Successfully ...";
            return true;
        }
    }
    else
    {
        cout << "\nUser (" << UsernameToUpdate << ") is Not Found!";
        return false;
    }
}

void ShowUpdateUsersScreen()
{
    DisplayHeaderScreen("\t  Update User Screen");

    vector<stUser> vUsers = LoadUsersDataFromFile(UsersFileName);
    string UsernameToUpdate = ReadUsername();

    UpdateUserByUsername(UsernameToUpdate, vUsers);
}

void ShowFindUsersScreen()
{
    DisplayHeaderScreen("\t   Find User Screen");

    stUser User;
    vector<stUser> vUsers = LoadUsersDataFromFile(UsersFileName);
    string UsernameToSearch = ReadUsername();

    if (FindUserByUsername(UsernameToSearch, vUsers, User))
        PrintUserCard(User);
    else
        cout << "\nUser (" << UsernameToSearch << ") is Not Found!";
}

void GoBackToManageUsersMenue()
{
    cout << "\n\nPress any key to go back Manage Users Menue...";
    system("pause>0");
    ShowManageUsersMenue();
}

short ReadManageUsersMenueOption()
{
    short Choice;

    cout << "\nChoose what do you want to do? [1:6]: ";
    cin >> Choice;

    return Choice;
}

void PerformManageUsersMenueOption(const enManageUsersMenueOptions& ManageUsersMenueOptions)
{
    switch (ManageUsersMenueOptions)
    {
    case enManageUsersMenueOptions::eUsersList:
        system("cls");
        ShowAllUsersScreen();
        GoBackToManageUsersMenue();
        break;

    case enManageUsersMenueOptions::eAddNewUser:
        system("cls");
        ShowAddNewUsersScreen();
        GoBackToManageUsersMenue();
        break;

    case enManageUsersMenueOptions::eDeleteUser:
        system("cls");
        ShowDeleteUsersScreen();
        GoBackToManageUsersMenue();
        break;

    case enManageUsersMenueOptions::eUpdateUser:
        system("cls");
        ShowUpdateUsersScreen();
        GoBackToManageUsersMenue();
        break;

    case enManageUsersMenueOptions::eFindUser:
        system("cls");
        ShowFindUsersScreen();
        GoBackToManageUsersMenue();
        break;

    case enManageUsersMenueOptions::eMainMenue2:
        ShowMainMenue();
        break;
    }
}

void ShowManageUsersMenue()
{

    if (!CheckAccessPermission(enMainMenuePermissions::pManageUsers))
    {
        ShowAccessDeniedScreen();
        GoBackToMainMenue();
        return;
    }

    system("cls");

    cout << "=========================================\n";
    cout << setw(41) << left << "\tManage Users Menue Screen";
    cout << "\n=========================================\n";
    cout << setw(41) << left << "\t[1] Show Users List."    << "\n";
    cout << setw(41) << left << "\t[2] Add New Users."      << "\n";
    cout << setw(41) << left << "\t[3] Delete Users."       << "\n";
    cout << setw(41) << left << "\t[4] Update Users."       << "\n";
    cout << setw(41) << left << "\t[5] Find Users."         << "\n";
    cout << setw(41) << left << "\t[6] Main Menue."         << "\n";
    cout << "=========================================";

    PerformManageUsersMenueOption((enManageUsersMenueOptions)ReadManageUsersMenueOption());
}


// Main Menue ...
void PrintClientRecord(const stClient& Client)
{
    cout << "| " << setw(15) << Client.AccountNumber;
    cout << "| " << setw(10) << Client.PinCode;
    cout << "| " << setw(40) << Client.Name;
    cout << "| " << setw(12) << Client.Phone;
    cout << "| " << setw(12) << Client.AccountBalance << "|\n";
}

void ShowAllClientsScreen()
{

    if (!CheckAccessPermission(enMainMenuePermissions::pClientList))
    {
        ShowAccessDeniedScreen();
        GoBackToMainMenue();
        return;
    }

    vector<stClient> vClients = LoadClientsDataFromFile(ClientsFileName);

    cout << "\n\t\t\t\t Client List (" << vClients.size() << ") Client(s).\n";

    cout << "____________________________________________________"
        << "________________________________________________\n\n";
    cout << "| " << left << setw(15) << "Account Number";
    cout << "| " << left << setw(10) << "PIN Code";
    cout << "| " << left << setw(40) << "Client Name";
    cout << "| " << left << setw(12) << "Phone";
    cout << "| " << left << setw(12) << "Balance" << "|\n";
    cout << "____________________________________________________"
        << "________________________________________________\n\n";

    if (vClients.size() == 0)
        cout << "|\t\t\t\t" << left << setw(67) << "No Clients Available In The System!" << "|\n";
    else
    {
        for (const stClient& Client : vClients)
            PrintClientRecord(Client);
    }

    cout << "____________________________________________________"
        << "________________________________________________\n" << endl;
}

bool ClientExistsByAccountNumber(string AccNumToAdd, const string& FileName)
{
    vector<stClient> vClients;
    ifstream MyFile(FileName);

    if (MyFile.is_open())
    {
        string Line;
        stClient Client;

        while (getline(MyFile, Line))
        {
            Client = ConvertDataLineToClientRecord(Line);

            if (Client.AccountNumber == AccNumToAdd)
            {
                MyFile.close();
                return true;
            }
        }

        MyFile.close();
    }

    return false;
}

stClient ReadNewClient()
{
    stClient Client;

    cout << "\nEnter Account Number : ";
    getline(cin >> ws, Client.AccountNumber);

    while (ClientExistsByAccountNumber(Client.AccountNumber, ClientsFileName))
    {
        cout << "Client with (" << Client.AccountNumber << ") already exists.";

        cout << "\n\nEnter another Account Number: ";
        getline(cin, Client.AccountNumber);
    }

    cout << "Enter PIN Code: ";
    getline(cin, Client.PinCode);

    cout << "Enter Name    : ";
    getline(cin, Client.Name);

    cout << "Enter Phone   : ";
    getline(cin, Client.Phone);

    cout << "Enter Account Balance: ";
    cin >> Client.AccountBalance;

    return Client;
}

void AddNewClient()
{
    stClient Client = ReadNewClient();
    AddDataLineToFile(ConvertRecordToDataLine(Client), ClientsFileName);
}

void AddNewClients()
{
    char AddMore = 'N';

    do
    {
        cout << "Adding New Client:\n";

        AddNewClient();

        cout << "\nClient Added Successfully ...";
        cout << "\n\nDo you want to add more? (Y/N): ";
        cin >> AddMore;
        cout << "\n-------------------------------------\n";

    } while (AddMore == 'Y' || AddMore == 'y');
}

void ShowAddNewClientsScreen()
{

    if (!CheckAccessPermission(enMainMenuePermissions::pAddNewClient))
    {
        ShowAccessDeniedScreen();
        GoBackToMainMenue();
        return;
    }


    DisplayHeaderScreen("\tAdd New Clients Screen");
    AddNewClients();
}

bool MarkClientForDeleteByAccountNumber(const string& AccNumToDelete, vector<stClient>& vClients)
{
    for (stClient& Client : vClients)
    {
        if (Client.AccountNumber == AccNumToDelete)
        {
            Client.MarkForDelete = true;
            return true;
        }
    }

    return false;
}

bool DeleteClientByAccountNumber(const string& AccNumToDelete, vector<stClient>& vClients)
{
    stClient Client;
    char Answer = 'N';

    if (FindClientByAccountNumber(AccNumToDelete, vClients, Client))
    {
        PrintClientCard(Client);

        cout << "\nAre you sure you want to delete this client? (Y/N): ";
        cin >> Answer;

        if (Answer == 'Y' || Answer == 'y')
        {
            MarkClientForDeleteByAccountNumber(AccNumToDelete, vClients);
            SaveClientsDataToFile(vClients, ClientsFileName);

            vClients = LoadClientsDataFromFile(ClientsFileName);
            cout << "\nClient Deleted Successfully ...";
            return true;
        }
    }
    else
    {
        cout << "\nClient with Account Number (" << AccNumToDelete << ") is Not Found!";
        return false;
    }
}

void ShowDeleteClientScreen()
{

    if (!CheckAccessPermission(enMainMenuePermissions::pDeleteClient))
    {
        ShowAccessDeniedScreen();
        GoBackToMainMenue();
        return;
    }


    DisplayHeaderScreen("\t Delete Client Screen");

    vector<stClient> vClients = LoadClientsDataFromFile(ClientsFileName);
    DeleteClientByAccountNumber(ReadClientAccountNumber(), vClients);
}

stClient ChangeClientRecord(const string& AccNumToUpdate)
{
    stClient Client;

    Client.AccountNumber = AccNumToUpdate;

    cout << "\nEnter PIN Code: ";
    getline(cin >> ws, Client.PinCode);

    cout << "Enter Name    : ";
    getline(cin, Client.Name);

    cout << "Enter Phone   : ";
    getline(cin, Client.Phone);

    cout << "Enter Account Balance: ";
    cin >> Client.AccountBalance;

    return Client;
}

bool UpdateClientByAccountNumber(const string& AccNumToUpdate, vector<stClient>& vClients)
{
    stClient Client;
    char Answer = 'N';

    if (FindClientByAccountNumber(AccNumToUpdate, vClients, Client))
    {
        PrintClientCard(Client);

        cout << "\nAre you sure you want to Update this client? (Y/N): ";
        cin >> Answer;

        if (Answer == 'Y' || Answer == 'y')
        {
            for (stClient& C : vClients)
            {
                if (C.AccountNumber == AccNumToUpdate)
                {
                    C = ChangeClientRecord(AccNumToUpdate);
                    break;
                }
            }

            SaveClientsDataToFile(vClients, ClientsFileName);
            cout << "\nClient Updated Successfully ...";
            return true;
        }
    }
    else
    {
        cout << "\nClient with Account Number (" << AccNumToUpdate << ") is Not Found!";
        return false;
    }

}

void ShowUpdateClientScreen()
{

    if (!CheckAccessPermission(enMainMenuePermissions::pUpdateClient))
    {
        ShowAccessDeniedScreen();
        GoBackToMainMenue();
        return;
    }


    DisplayHeaderScreen("\tUpdate Client Info Screen");

    vector<stClient> vClients = LoadClientsDataFromFile(ClientsFileName);
    UpdateClientByAccountNumber(ReadClientAccountNumber(), vClients);
}

void ShowFindClientScreen()
{

    if (!CheckAccessPermission(enMainMenuePermissions::pFindClient))
    {
        ShowAccessDeniedScreen();
        GoBackToMainMenue();
        return;
    }


    DisplayHeaderScreen("\t Find Client Screen");

    stClient Client;
    vector<stClient> vClients = LoadClientsDataFromFile(ClientsFileName);
    string AccNumToSearch = ReadClientAccountNumber();

    if (FindClientByAccountNumber(AccNumToSearch, vClients, Client))
        PrintClientCard(Client);
    else
        cout << "\nClient with Account Number (" << AccNumToSearch << ") is Not Found!";
}

short ReadMainMenueOption()
{
    short Choice;

    cout << "\nChoose what do you want to do? [1:8]: ";
    cin >> Choice;

    return Choice;
}

void PerformMainMenueOption(const enMainMenueOptions& MainMenueOption)
{
    switch (MainMenueOption)
    {
    case enMainMenueOptions::eClienstsList:
        system("cls");
        ShowAllClientsScreen();
        GoBackToMainMenue();
        break;

    case enMainMenueOptions::eAddNewClient:
        system("cls");
        ShowAddNewClientsScreen();
        GoBackToMainMenue();
        break;

    case enMainMenueOptions::eDeleteClient:
        system("cls");
        ShowDeleteClientScreen();
        GoBackToMainMenue();
        break;

    case enMainMenueOptions::eUpdateClient:
        system("cls");
        ShowUpdateClientScreen();
        GoBackToMainMenue();
        break;

    case enMainMenueOptions::eFindClient:
        system("cls");
        ShowFindClientScreen();
        GoBackToMainMenue();
        break;

    case enMainMenueOptions::eTransactions:
        ShowTransactionsMenue();
        break;

    case enMainMenueOptions::eManageUser:
        ShowManageUsersMenue();
        break;

    case enMainMenueOptions::eLogout:
        Login();
        break;

    }
}

void ShowMainMenue()
{
    system("cls");

    cout << "=================================================\n";
    cout << setw(45) << left << "\t\tMain Menue Screen";
    cout << "\n=================================================\n";
    cout << setw(45) << left << "\t[1] Show Client List."   << "\n";
    cout << setw(45) << left << "\t[2] Add New Client."     << "\n";
    cout << setw(45) << left << "\t[3] Delete Client."      << "\n";
    cout << setw(45) << left << "\t[4] Update Client Info." << "\n";
    cout << setw(45) << left << "\t[5] Find Client."        << "\n";
    cout << setw(45) << left << "\t[6] Transactions."       << "\n";
    cout << setw(45) << left << "\t[7] Manage Users."       << "\n";
    cout << setw(45) << left << "\t[8] Logout."             << "\n";
    cout << "=================================================";

    PerformMainMenueOption((enMainMenueOptions)ReadMainMenueOption());
}


bool LoadUserinfo(const string& Username, const string& Password)
{
    if (FindUserByUsernameAndPassword(Username, Password, CurrentUser))
        return true;
    else
        return false;
}

void Login()
{
    string Username, Password;

    bool LoginFailed = false;

    do
    {
        system("cls");
        DisplayHeaderScreen("\t    Login Screen");

        if (LoginFailed)
            cout << "\nInvalid Username/Password!\n";

        cout << "\nEnter Username: ";
        cin >> Username;

        cout << "Enter Password: ";
        cin >> Password;

        LoginFailed = !LoadUserinfo(Username, Password);

    } while (LoginFailed);

    ShowMainMenue();
}



int main()
{
    Login();

    system("pause>0");
    return 0;
}