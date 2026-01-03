// Project 1 Bank Extension 2

#include <iostream>
#include <string>
#include <fstream>
#include <vector>
#include <iomanip>

using namespace std;

enum enMaineMenuPermissions
{
	eAll = -1, pListClients = 1, pAddNewClient = 2, pDeleteClient = 4,
	pUpdateClients = 8, pFindClient = 16, pTransactions = 32, pManageUsers = 64
};

struct stUser
{
	string Username;
	string Password;
	int Permissions;
	bool MarkForDelete = false;
};

struct sClient
{
	string AccountNumber;
	string PinCode;
	string Name;
	string Phone;
	double AccountBalance;
	bool MarkForDelete = false;
};


void ShowMainMenue();
void ShowTransactionsScreen();
bool CheckAccessPermission(enMaineMenuPermissions Permission);
void ShowManageUsersMenue();
void Login();

const string ClientsFileName = "Clients.txt";
const string UsersFileName = "Users.txt";

stUser CurrentUser;

vector<string> SplitString(string S1, string Delim)
{
	vector<string>vString;
	string sWord;
	short Pos = 0;

	while ((Pos = S1.find(Delim)) != std::string::npos)
	{
		sWord = S1.substr(0, Pos);
		if (sWord != "")
		{
			vString.push_back(sWord);
		}
		S1.erase(0, Pos + Delim.length());
	}
	if (S1 != "")
	{
		vString.push_back(S1);
	}
	return vString;
}

stUser ConnvertUserLineToRecord(string Line, string Seperator = "#//#")
{
	stUser User;
	vector<string>vUserData;

	vUserData = SplitString(Line, Seperator);

	User.Username = vUserData[0];
	User.Password = vUserData[1];
	User.Permissions = stoi(vUserData[2]);

	return User;
}

string ConvertUserRecordToLine(stUser User, string Seperator = "#//#")
{
	string stUserRecord = "";

	stUserRecord += User.Username + Seperator;
	stUserRecord += User.Password + Seperator;
	stUserRecord += to_string(User.Permissions);

	return stUserRecord;
}

sClient ConnvertLineToRecord(string Line, string Seperator = "#//#")
{
	sClient Client;
	vector<string>vClientData;

	vClientData = SplitString(Line, Seperator);

	Client.AccountNumber = vClientData[0];
	Client.PinCode = vClientData[1];
	Client.Name = vClientData[2];
	Client.Phone = vClientData[3];
	Client.AccountBalance = stod(vClientData[4]);

	return Client;
}

string ConvertRecordToLine(sClient Client, string Seperator = "#//#")
{
	string stClientRecord = "";

	stClientRecord += Client.AccountNumber + Seperator;
	stClientRecord += Client.PinCode + Seperator;
	stClientRecord += Client.Name + Seperator;
	stClientRecord += Client.Phone + Seperator;
	stClientRecord += to_string(Client.AccountBalance);

	return stClientRecord;
}

bool ClientExistsByAccountNumber(string AccountNumber, string FileName)
{
	vector<sClient>vClient;
	fstream MyFile;
	MyFile.open(FileName, ios::in);

	if (MyFile.is_open())
	{
		string Line;
		sClient Client;

		while (getline(MyFile, Line))
		{
			Client = ConnvertLineToRecord(Line);
			if (Client.AccountNumber == AccountNumber)
			{
				MyFile.close();
				return true;
			}
			vClient.push_back(Client);
		}
		MyFile.close();
	}
	return false;
}

bool UserExistsByUsername(string Username, string FileName)
{
	fstream MyFile;
	MyFile.open(FileName, ios::in);//read Mode
	if (MyFile.is_open())
	{
		string Line;
		stUser User;
		while (getline(MyFile, Line))
		{
			User = ConnvertUserLineToRecord(Line);
			if (User.Username == Username)
			{
				MyFile.close();
				return true;
			}
		}
		MyFile.close();
	}
	return false;
}

sClient ReadeNewClient()
{
	sClient Client;

	cout << "Enter Account Numbe? :";
	getline(cin >> ws, Client.AccountNumber);

	while (ClientExistsByAccountNumber(Client.AccountNumber, ClientsFileName))
	{
		cout << "Client With [" << Client.AccountNumber << "] Already Exists ,Please Enter Another Acoount Number ";
		getline(cin >> ws, Client.AccountNumber);

	}

	cout << "Enter PIN Code? :";
	getline(cin, Client.PinCode);

	cout << "Enter Name? :";
	getline(cin, Client.Name);

	cout << "Enter Phone? :";
	getline(cin, Client.Phone);

	cout << "Enter Account Balance? :";
	cin >> Client.AccountBalance;

	return Client;
}

int ReadPermissionsToSet()
{
	int Permissions = 0;
	char Answer = 'n';

	cout << "Do You Want To Give Full Access ? y/n? ";
	cin >> Answer;

	if (Answer == 'y' || Answer == 'Y')
	{
		return -1;
	}

	cout << "\nDo You Want To Give Access To : \n";

	cout << "\nShow Clients List ? y/n?";
	cin >> Answer;
	if (Answer == 'y' || Answer == 'Y')
	{
		Permissions += enMaineMenuPermissions::pListClients;
	}

	cout << "\nAdd New Client ? y/n?";
	cin >> Answer;
	if (Answer == 'y' || Answer == 'Y')
	{
		Permissions += enMaineMenuPermissions::pAddNewClient;
	}

	cout << "\nDelete Client ? y/n?";
	cin >> Answer;
	if (Answer == 'y' || Answer == 'Y')
	{
		Permissions += enMaineMenuPermissions::pDeleteClient;
	}

	cout << "\nUpdate Client ? y/n?";
	cin >> Answer;
	if (Answer == 'y' || Answer == 'Y')
	{
		Permissions += enMaineMenuPermissions::pUpdateClients;
	}

	cout << "\nFind Client ? y/n?";
	cin >> Answer;
	if (Answer == 'y' || Answer == 'Y')
	{
		Permissions += enMaineMenuPermissions::pFindClient;
	}

	cout << "\nTransactions ? y/n?";
	cin >> Answer;
	if (Answer == 'y' || Answer == 'Y')
	{
		Permissions += enMaineMenuPermissions::pTransactions;
	}

	cout << "\nManage Users ? y/n?";
	cin >> Answer;
	if (Answer == 'y' || Answer == 'Y')
	{
		Permissions += enMaineMenuPermissions::pManageUsers;
	}

	return Permissions;
}

stUser ReadNewUser()
{
	stUser User;

	cout << "Enter Username ";
	getline(cin >> ws, User.Username);


	while (UserExistsByUsername(User.Username, UsersFileName))
	{
		cout << "\nUser With [" << User.Username << "] Already Exists , Enter Another User Name ";
		getline(cin >> ws, User.Username);

	}

	cout << "Enter Password? ";
	cin >> User.Password;

	User.Permissions = ReadPermissionsToSet();

	return User;
}

vector<stUser>LoadUsersDataFromFile(string FileName)
{
	vector<stUser>vUsers;
	fstream MyFile;
	MyFile.open(FileName, ios::in);

	if (MyFile.is_open())
	{
		string Line;
		stUser User;

		while (getline(MyFile, Line))
		{
			User = ConnvertUserLineToRecord(Line);
			vUsers.push_back(User);
		}
		MyFile.close();
	}
	return vUsers;
}

vector<sClient>LoadClientsDataFromFile(string FileName)
{
	vector<sClient>vClients;
	fstream MyFile;
	MyFile.open(FileName, ios::in);

	if (MyFile.is_open())
	{
		string Line;
		sClient Clients;

		while (getline(MyFile, Line))
		{
			Clients = (ConnvertLineToRecord(Line));
			vClients.push_back(Clients);
		}
		MyFile.close();
	}
	return vClients;
}

void PrintClintRecordLine(sClient Client)
{
	cout << "| " << setw(15) << left << Client.AccountNumber;
	cout << "| " << setw(10) << left << Client.PinCode;
	cout << "| " << setw(40) << left << Client.Name;
	cout << "| " << setw(12) << left << Client.Phone;
	cout << "| " << setw(12) << left << Client.AccountBalance;
}

void PrintUserRecordLine(stUser User)
{
	cout << "| " << setw(15) << left << User.Username;
	cout << "| " << setw(10) << left << User.Password;
	cout << "| " << setw(40) << left << User.Permissions;
}

void PrintClientRecordBalanceLine(sClient Client)
{

	cout << "| " << setw(15) << left << Client.AccountNumber;
	cout << "| " << setw(40) << left << Client.Name;
	cout << "| " << setw(12) << left << Client.AccountBalance;

}

void ShowAccessDeniedMessage()
{
	cout << "\n------------------------------------\n";
	cout << "Access Denied, \nYou dont Have Permission To Do this, \nPlease Conact Your Admin.";
	cout << "\n------------------------------------\n";
}

void ShowAllClientsScreen()
{
	if (!CheckAccessPermission(enMaineMenuPermissions::pListClients))
	{
		ShowAccessDeniedMessage();
		return;
	}

	vector<sClient>vClients = LoadClientsDataFromFile(ClientsFileName);

	cout << "\n\t\t\t\t\tClint List(" << vClients.size() << ")Clint/s.";
	cout << "\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;

	cout << "| " << left << setw(15) << "Client.AccountNumber";
	cout << "| " << left << setw(10) << "Client.PinCode";
	cout << "| " << left << setw(40) << "Client.Name";
	cout << "| " << left << setw(12) << "Client.Phone";
	cout << "| " << left << setw(12) << "Client.AccountBalance";

	cout << "\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;

	if (vClients.size() == 0)
	{
		cout << "\t\t\tNo Clients Available In The System!";
		cout << endl;
	}

	else

		for (sClient Client : vClients)
		{
			PrintClintRecordLine(Client);
			cout << endl;
		}
	cout << "\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;
}

void ShowAllUsersScreen()
{
	vector<stUser>vUsers = LoadUsersDataFromFile(UsersFileName);

	cout << "\n\t\t\t\t\tUsers List(" << vUsers.size() << ")Users(s).";
	cout << "\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;

	cout << "| " << left << setw(15) << "User Name";
	cout << "| " << left << setw(10) << "Password";
	cout << "| " << left << setw(40) << "Permissions";
	
	cout << "\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;

	if (vUsers.size() == 0)
		cout << "\t\t\t\tNo Users Available In The System!";
		

	else

		for (stUser User : vUsers)
		{
			PrintUserRecordLine(User);
			cout << endl;
		}
	cout << "\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;
}

void ShowTotalBalance()
{
	vector<sClient>vClient = LoadClientsDataFromFile(ClientsFileName);

	cout << "\n\t\t\t\t\tBalance List (" << vClient.size() << ") Client(s).";
	cout << "\n_____________________________________________________";
	cout << "______________________________________\n" << endl;

	cout << "| " << left << setw(15) << "Account Number";
	cout << "| " << left << setw(40) << "Client Name";
	cout << "| " << left << setw(12) << "Balance";
	cout << "\n_____________________________________________________";
	cout << "______________________________________\n" << endl;

	double TotalBalance = 0;

	if (vClient.size() == 0)

		cout << "\t\t\t\tNo Client Available In The System!";
	else

		for (sClient Client : vClient)
		{
			PrintClientRecordBalanceLine(Client);
			TotalBalance += Client.AccountBalance;
			cout << endl;
		}
	cout << "\n_____________________________________________________";
	cout << "______________________________________\n" << endl;
	cout << "\t\t\t\t\t    Total Balances = " << TotalBalance;


}

void PrintClintCard(sClient Client)
{
	cout << "\nThe Following is The Extracted Clint Record :\n";
	cout << "\nAccount Number  :" << Client.AccountNumber;
	cout << "\nPIN Code        :" << Client.PinCode;
	cout << "\nName            :" << Client.Name;
	cout << "\nPhone           :" << Client.Phone;
	cout << "\nAccount Balance :" << Client.AccountBalance;
}

void PrintUserCard(stUser User)
{
	cout << "\nThe following are the user details:\n";
	cout << "-----------------------------------";
	cout << "\nUsername : " << User.Username;
	cout << "\nPassword : " << User.Password;
	cout << "\nPermissions : " << User.Permissions;
	cout << "\n-----------------------------------\n";
}

bool FindClientFromAccountNumber(string AccountNumber, vector<sClient>&vClient, sClient& Client)
{
	for (sClient C : vClient)
	{
		if (C.AccountNumber == AccountNumber)
		{
			Client = C;
			return true;
		}
	}
	return false;
}

bool FindUserByUsername(string Username, vector <stUser> vUsers, stUser& User)
{
	for (stUser C : vUsers)
	{
		if (C.Username == Username)
		{
			User = C;
			return true;
		}
	}
	return false;
}

bool FindUserByUsernameAndPassword(string Username, string Password, stUser& User)
{
	vector<stUser>vUsers = LoadUsersDataFromFile(UsersFileName);

	for (stUser& U : vUsers)
	{
		if (U.Username == Username && U.Password == Password)
		{
			User = U;
			return true;
		}
	}
	return false;
}

sClient ChangeClientRecord(string AccountNumber)
{
	sClient Client;
	Client.AccountNumber = AccountNumber;

	cout << "\n\nEnter PINcode? ";
	getline(cin >> ws, Client.PinCode);

	cout << "Enter Name? ";
	getline(cin, Client.Name);

	cout << "Enter Phone? ";
	getline(cin, Client.Phone);

	cout << "Account Balance? ";
	cin >> Client.AccountBalance;

	return Client;
}

stUser ChangeUserRecord(string Username)
{
	stUser User;
	User.Username = Username;
	cout << "\n\nEnter Password? ";
	getline(cin >> ws, User.Password);
	User.Permissions = ReadPermissionsToSet();
	return User;
}

bool MarkClientForDeleteByAccountNumber(string AccountNumber, vector<sClient>& vClient)
{
	for (sClient& C : vClient)
	{
		if (C.AccountNumber == AccountNumber)
		{
			C.MarkForDelete = true;
			return true;
		}
	}
	return false;
}

bool MarkUserForDeleteByUsername(string Username, vector<stUser>& vUser)
{
	for (stUser& U : vUser)
	{
		if (U.Username == Username)
		{
			U.MarkForDelete = true;
			return true;
		}
	}
	return false;
}

vector<sClient>SaveClientsToFile(string FileName, vector<sClient>&vClients)
{
	fstream MyFile;

	MyFile.open(FileName, ios::out);

	string DataLine;

	if (MyFile.is_open())
	{
		for (sClient C : vClients)
		{

			if (C.MarkForDelete == false)
			{
				DataLine = ConvertRecordToLine(C);
				MyFile << DataLine << endl;
			}

		}
		MyFile.close();
	}
	return vClients;
}

vector<stUser>SaveUsersDataToFile(string FileName, vector<stUser>&vUsers)
{
	fstream MyFile;

	MyFile.open(FileName, ios::out);

	string DataLine;

	if (MyFile.is_open())
	{
		for (stUser U : vUsers)
		{

			if (U.MarkForDelete == false)
			{
				DataLine = ConvertUserRecordToLine(U);
				MyFile << DataLine << endl;
			}

		}
		MyFile.close();
	}
	return vUsers;
}

void AddDataLineToFile(string FileName, string stDataLine)
{
	fstream MyFile;
	MyFile.open(FileName, ios::out | ios::app);

	if (MyFile.is_open())
	{
		MyFile << stDataLine << endl;
		MyFile.close();
	}
}

void AddNewClient()
{
	sClient Client;
	Client = ReadeNewClient();
	AddDataLineToFile(ClientsFileName, ConvertRecordToLine(Client));
}

void AddNewUser()
{
	stUser User;
	User = ReadNewUser();
	AddDataLineToFile(UsersFileName, ConvertUserRecordToLine(User));
}

void AddNewClients()
{
	if (!CheckAccessPermission(enMaineMenuPermissions::pAddNewClient))
	{
		ShowAccessDeniedMessage();
		return;
	}

	char AddMore = 'Y';

	do
	{
		system("cls");
		cout << "Adding New Clients :\n\n";
		AddNewClient();
		cout << "Client Added Seccssfuly, Do You Want To Add More Clients?:Y or N ";
		cin >> AddMore;

	} while (toupper(AddMore) == 'Y');
}

void AddNewUsers()
{
	char AddMore = 'Y';

	do
	{
		system("cls");
		cout << "Adding New User :\n\n";
		AddNewUser();
		cout << "User Added Seccssfuly, Do You Want To Add More Users?:Y or N ";
		cin >> AddMore;

	} while (toupper(AddMore) == 'Y');
}

bool DeleteClientByAccountNumber(string AccountNumber, vector<sClient>& vClients)
{
	sClient Client;
	char Answer = 'n';

	if (FindClientFromAccountNumber(AccountNumber, vClients, Client))
	{
		PrintClintCard(Client);

		cout << "\n\nAre You Sure You Want To Delete This Account ? y/n ";
		cin >> Answer;

		if (Answer == 'Y' || Answer == 'y')
		{
			MarkClientForDeleteByAccountNumber(AccountNumber, vClients);
			SaveClientsToFile(ClientsFileName, vClients);

			vClients = LoadClientsDataFromFile(ClientsFileName);

			cout << "Client Deleted Successfully.";
			return true;
		}

		else
		{
			cout << "Client With Account Number : " << AccountNumber << "Is Not Found!";
			return false;
		}

	}
	return false;
}

bool DeleteUserByUsername(string Username, vector <stUser>& vUsers)
{
	if (Username == "Admin")
	{
		cout << "\n\nYou cannot Delete This User.";
		return false;
	}
	
	stUser User;
	char Answer = 'n';
	if (FindUserByUsername(Username, vUsers, User))
	{
		
		PrintUserCard(User);
		cout << "\n\nAre you sure you want delete this User? y/n ? ";
		cin >> Answer;
		if (Answer == 'y' || Answer == 'Y')
		{
			MarkUserForDeleteByUsername(Username, vUsers);
			SaveUsersDataToFile(UsersFileName, vUsers);
			//Refresh Clients
			vUsers = LoadUsersDataFromFile(UsersFileName);
			cout << "\n\nUser Deleted Successfully.";
			return true;
		}
	}
	else
	{
		cout << "\nUser with Username (" << Username << ") is Not Found!";
			return false;
	}
	return false;
}

bool UpdateClientByAccountNumber(string AccountNumber, vector<sClient>& vClients)
{
	sClient Client;
	char Answer = 'n';

	if (FindClientFromAccountNumber(AccountNumber, vClients, Client))
	{
		PrintClintCard(Client);

		cout << "\n\nAre You Sure You Want To Update This Account ? y/n ";
		cin >> Answer;

		if (Answer == 'Y' || Answer == 'y')
		{
			for (sClient& C : vClients)
			{
				if (C.AccountNumber == AccountNumber)
				{
					C = ChangeClientRecord(AccountNumber);
					break;
				}
			}


			SaveClientsToFile(ClientsFileName, vClients);

			cout << "Client Updated Successfully.";
			return true;
		}

		else
		{
			cout << "Client With Account Number : " << AccountNumber << "Is Not Found!";
			return false;
		}

	}
	return false;
}

bool UpdateUserByUsername(string UserName,vector<stUser>& vUsers)
{
	stUser User;
	char Answer = 'n';

	if (FindUserByUsername(UserName, vUsers, User))
	{
		PrintUserCard(User);

		cout << "\n\nAre You Sure You Want To Update This Account ? y/n ";
		cin >> Answer;

		if (Answer == 'Y' || Answer == 'y')
		{
			for (stUser& U : vUsers)
			{
				if (U.Username == UserName)
				{
					U = ChangeUserRecord(UserName);
					break;
				}
			}


			SaveUsersDataToFile(UsersFileName, vUsers);

			cout << "User Updated Successfully.";
			return true;
		}

		else
		{
			cout << "User With Account Number : " << UserName << "Is Not Found!";
			return false;
		}

	}
	return false;
}

bool DepositBalanceToClientByAccountNumber(string AccountNumber, double Amount, vector<sClient>&vClients)
{
	char Answer = 'n';

	cout << "\n\nAre You Sure You Want Prefrmm This Transaction ? y/n? ";
	cin >> Answer;

	if (Answer == 'Y' || Answer == 'y')
	{

		for (sClient& C : vClients)
		{

			if (C.AccountNumber == AccountNumber)
			{
				C.AccountBalance += Amount;
				SaveClientsToFile(ClientsFileName, vClients);
				cout << "\n\nDone Successfully. New Balance Is: " << C.AccountBalance;

				return true;
			}

		}
		return false;
	}
	return false;

}

string ReadClientAccountNumber()
{
	string AccountNumber = "";

	cout << "\nPlease Enter Account Number ? ";
	cin >> AccountNumber;
	return AccountNumber;
}

string ReadUserName()
{
	string Username = "";
	cout << "\nPlease enter Username? ";
	cin >> Username;
	return Username;
}

void ShowListUsersScreen()
{
	ShowAllUsersScreen();
}

void ShowClientDeleteScreen()
{
	if (!CheckAccessPermission(enMaineMenuPermissions::pDeleteClient))
	{
		ShowAccessDeniedMessage();
		return;
	}

	cout << "\n-----------------------------------\n";
	cout << "\tDelete Client Screen";
	cout << "\n-----------------------------------\n";

	vector<sClient>vClient = LoadClientsDataFromFile(ClientsFileName);
	string AccountNumber = ReadClientAccountNumber();
	DeleteClientByAccountNumber(AccountNumber, vClient);
}

void ShowDeleteUserScreen()
{

	cout << "\n-----------------------------------\n";
	cout << "\tDelete User Screen";
	cout << "\n-----------------------------------\n";

	vector<stUser>vUser = LoadUsersDataFromFile(UsersFileName);
	string Username = ReadUserName();
	DeleteUserByUsername(Username, vUser);
}

void ShowUpdateClientScreen()
{
	if (!CheckAccessPermission(enMaineMenuPermissions::pUpdateClients))
	{
		ShowAccessDeniedMessage();
		return;
	}

	cout << "\n-----------------------------------\n";
	cout << "\tUpdate Client Info Screen";
	cout << "\n-----------------------------------\n";

	vector<sClient>vClient = LoadClientsDataFromFile(ClientsFileName);
	string AccountNumber = ReadClientAccountNumber();
	UpdateClientByAccountNumber(AccountNumber, vClient);
}

void ShowUpdateUserScreen()
{
	
	cout << "\n-----------------------------------\n";
	cout << "\tUpdate Users Screen";
	cout << "\n-----------------------------------\n";
	vector <stUser> vUsers = LoadUsersDataFromFile(UsersFileName);
	string Username = ReadUserName();
	UpdateUserByUsername(Username, vUsers);
}

void ShowAddNewClientsScreen()
{
	if (!CheckAccessPermission(enMaineMenuPermissions::pAddNewClient))
	{
		ShowAccessDeniedMessage();
		return;
	}

	cout << "\n-----------------------------------\n";
	cout << "\tAdd New Clients Screen";
	cout << "\n-----------------------------------\n";

	AddNewClients();
}

void ShowAddNewUserScreen()
{
	
	cout << "\n-----------------------------------\n";
	cout << "\tAdd New User Screen";
	cout << "\n-----------------------------------\n";

	AddNewUsers();
}

void ShowFindClientScreen()
{
	if (!CheckAccessPermission(enMaineMenuPermissions::pFindClient))
	{
		ShowAccessDeniedMessage();
		return;
	}

	cout << "\n-----------------------------------\n";
	cout << "\tFind Clients Screen";
	cout << "\n-----------------------------------\n";

	vector<sClient>vClients = LoadClientsDataFromFile(ClientsFileName);
	sClient Client;
	string AccountNumber = ReadClientAccountNumber();

	if (FindClientFromAccountNumber(AccountNumber, vClients, Client))
		PrintClintCard(Client);

	else
		cout << "Client With Account Number [" << AccountNumber << "] Is Not Found";
}

void ShowFindUserScreen()
{
	cout << "\n-----------------------------------\n";
	cout << "\tFind Users Screen";
	cout << "\n-----------------------------------\n";

	vector<stUser>vUsers = LoadUsersDataFromFile(UsersFileName);
	stUser User;
	string UserName = ReadUserName();

	if (FindUserByUsername(UserName, vUsers, User))
		PrintUserCard(User);

	else
		cout << "Client With Account Number [" << UserName << "] Is Not Found";
}

void ShowTotalBalanceScreen()
{
	ShowTotalBalance();
}

bool CheckAccessPermission(enMaineMenuPermissions Permission)
{
	if (CurrentUser.Permissions == enMaineMenuPermissions::eAll)
		return true;

	if ((Permission & CurrentUser.Permissions) == Permission)
		return true;

	else
		return false;

}

void ShowEndScreen()
{
	cout << "\n-----------------------------------\n";
	cout << "\tProgram Ends :-)";
	cout << "\n-----------------------------------\n";
}

void ShowDepositScreen()
{
	cout << "\n-----------------------------------\n";
	cout << "\tDeposit Screen";
	cout << "\n-----------------------------------\n";

	vector<sClient>vClients = LoadClientsDataFromFile(ClientsFileName);
	sClient Client;
	string AccountNumber = ReadClientAccountNumber();

	while (!FindClientFromAccountNumber(AccountNumber, vClients, Client))
	{
		cout << "Client With [" << AccountNumber << "] Does Not Exist.";
		AccountNumber = ReadClientAccountNumber();
	}

	PrintClintCard(Client);

	double Amount = 0;
	cout << "\nPlease Enter Deposit Amount? ";
	cin >> Amount;

	DepositBalanceToClientByAccountNumber(AccountNumber, Amount, vClients);
}

void ShowWithDrawScreen()
{
	cout << "\n-----------------------------------\n";
	cout << "\tWithdraw Screen";
	cout << "\n-----------------------------------\n";

	vector<sClient>vClients = LoadClientsDataFromFile(ClientsFileName);
	sClient Client;
	string AccountNumber = ReadClientAccountNumber();

	while (!FindClientFromAccountNumber(AccountNumber, vClients, Client))
	{
		cout << "Client With [" << AccountNumber << "] Does Not Exist.";
		AccountNumber = ReadClientAccountNumber();
	}

	PrintClintCard(Client);

	double Amount = 0;
	cout << "\nPlease Enter Withdraw Amount? ";
	cin >> Amount;

	while (Amount > Client.AccountBalance)
	{
		cout << "\nAmount Exceeds The Balance, You Can Withdraw Up To: [" << Client.AccountBalance << "]";
		cout << "Please Enter Another Amount ?";
		cin >> Amount;
	}

	DepositBalanceToClientByAccountNumber(AccountNumber, Amount * -1, vClients);
}

enum enTransactiosMenueOptions
{
	eDeposit = 1, eWithDrew = 2, eShowTotalBalance = 3, eShowMainMenue = 4
};

enum enManageUsersMenueOptions
{
	eListUsers = 1, eAddNewUser = 2, eDeleteUser = 3,
	eUpdateUser = 4, eFindUser = 5, eMainMenue = 6
};

enum enMainMenueOptions
{
	eListClient = 1, eAddNewClient = 2, eDeleteClient = 3,
	eUpdateClient = 4, eFindClient = 5, eTransactions = 6,
	eManageUsers = 7, eLogout = 8
};

void GoBackToMainMenue()
{
	cout << "\n\nPress Any Key To Go Back To Main Menue...";
	system("pause>0");
	ShowMainMenue();
}

void GoBackToTransActionsMenue()
{
	cout << "\n\nPress Any Key To GO Back To Transacions Menue...";
	system("Pause>0");
	ShowTransactionsScreen();
}

void GoBackToManageUsersMenue()
{
	cout << "\n\nPress any key to go back to Transactions Menue...";
	system("pause>0");
	ShowManageUsersMenue();
}

short ReadMainMenueOption()
{
	cout << "Choose Waht Do You Want to do? [1 to 8]";
	short Choice = 0;
	cin >> Choice;

	return Choice;
}

short ReadTransactionsMenueOption()
{
	cout << "Choose Waht Do You Want to do? [1 to 4]";
	short Choice = 0;
	cin >> Choice;

	return Choice;
}

short ReadMangeUsersMenueOption()
{
	cout << "Choose Waht Do You Want to do? [1 to 6]";
	short Choice = 0;
	cin >> Choice;

	return Choice;
}

void PerfromManageUsersMenueOption(enManageUsersMenueOptions ManageUsersOpsion)
{
	switch (ManageUsersOpsion)
	{
	case enManageUsersMenueOptions::eListUsers:
	{
		system("cls");
		ShowListUsersScreen();
		GoBackToManageUsersMenue();
		break;
	}

	case enManageUsersMenueOptions::eAddNewUser:
	{
		system("cls");
		ShowAddNewUserScreen();		
		GoBackToManageUsersMenue();
		break;
	}

	case enManageUsersMenueOptions::eDeleteUser:
	{
		system("cls");
		ShowDeleteUserScreen();
		GoBackToManageUsersMenue();
		break;
	}

	case enManageUsersMenueOptions::eUpdateUser:
	{
		system("cls");
		ShowUpdateUserScreen();
		GoBackToManageUsersMenue();
		break;
	}

	case enManageUsersMenueOptions::eFindUser:
	{
		system("cls");
		ShowFindUserScreen();
		GoBackToManageUsersMenue();
		break;
	}

	case enManageUsersMenueOptions::eMainMenue:
	{
		ShowMainMenue();
	}

	}
}

void ShowManageUsersMenue()
{
	if (!CheckAccessPermission(enMaineMenuPermissions::pManageUsers))
	{
		ShowAccessDeniedMessage();
		return;
	}

	system("cls");
	cout << "===========================================\n";
	cout << "\t\tManage Users Menue Screen\n";
	cout << "===========================================\n";
	cout << "\t[1] List Users.\n";
	cout << "\t[2] Add New User.\n";
	cout << "\t[3] Delete User.\n";
	cout << "\t[4] Update User.\n";
	cout << "\t[5] Find User.\n";
	cout << "\t[6] Main Menue.\n";
	cout << "===========================================\n";

	PerfromManageUsersMenueOption((enManageUsersMenueOptions)ReadMangeUsersMenueOption());

}

void PerfromMainMenueOptions(enMainMenueOptions MainMenueOptions)
{
	switch (MainMenueOptions)
	{
	case enMainMenueOptions::eListClient:
	{
		system("Cls");
		ShowAllClientsScreen();
		GoBackToMainMenue();
		break;
	}

	case enMainMenueOptions::eAddNewClient:
	{
		system("Cls");
		ShowAddNewClientsScreen();
		GoBackToMainMenue();
		break;
	}

	case enMainMenueOptions::eDeleteClient:
	{
		system("Cls");
		ShowClientDeleteScreen();
		GoBackToMainMenue();
		break;
	}

	case enMainMenueOptions::eUpdateClient:
	{
		system("Cls");
		ShowUpdateClientScreen();
		GoBackToMainMenue();
		break;
	}

	case enMainMenueOptions::eFindClient:
	{
		system("Cls");
		ShowFindClientScreen();
		GoBackToMainMenue();
		break;
	}

	case enMainMenueOptions::eTransactions:
	{
		system("Cls");
		ShowTransactionsScreen();
		GoBackToMainMenue();
		break;
	}

	case enMainMenueOptions::eManageUsers:
	{
		system("Cls");
		ShowManageUsersMenue();
		break;

	}

	case enMainMenueOptions::eLogout:
	{
		system("Cls");
		//ShowEndScreen();
		Login();
		break;
	}


	}
}

void PerfromTransactiosMenueOptions(enTransactiosMenueOptions TransactionsMenueOptions)
{
	switch (TransactionsMenueOptions)
	{
	case enTransactiosMenueOptions::eDeposit:
	{
		system("Cls");
		ShowDepositScreen();
		GoBackToTransActionsMenue();
		break;
	}

	case enTransactiosMenueOptions::eWithDrew:
	{
		system("Cls");
		ShowWithDrawScreen();
		GoBackToTransActionsMenue();
		break;
	}

	case enTransactiosMenueOptions::eShowTotalBalance:
	{
		system("Cls");
		ShowTotalBalanceScreen();
		GoBackToTransActionsMenue();
		break;
	}

	case enTransactiosMenueOptions::eShowMainMenue:
	{
		ShowMainMenue();
	}

	}
}

void ShowTransactionsScreen()
{
	if (!CheckAccessPermission(enMaineMenuPermissions::pTransactions))
	{
		ShowAccessDeniedMessage();
		return;
	}

	system("cls");
	cout << "===========================================\n";
	cout << "\t\tTransActions Menue Screen\n";
	cout << "===========================================\n";
	cout << "\t[1] Deposit.\n";
	cout << "\t[2] Withdraw.\n";
	cout << "\t[3] Total Balance.\n";
	cout << "\t[4] Main Menue.\n";
	cout << "===========================================\n";
	PerfromTransactiosMenueOptions((enTransactiosMenueOptions)ReadTransactionsMenueOption());
}

void ShowMainMenue()
{
	system("cls");
	cout << "===========================================\n";
	cout << "\t\tMain Menue Screen\n";
	cout << "===========================================\n";
	cout << "\t[1] Show Client List.\n";
	cout << "\t[2] Add New Client.\n";
	cout << "\t[3] Delete Client.\n";
	cout << "\t[4] Update Client Info.\n";
	cout << "\t[5] Find Client.\n";
	cout << "\t[6] Transactions.\n";
	cout << "\t[7] Manage Users.\n";
	cout << "\t[8] Logout.\n";
	cout << "===========================================\n";
	PerfromMainMenueOptions((enMainMenueOptions)ReadMainMenueOption());
}

bool LoadUserInfo(string Username,string Password)
{
	if (FindUserByUsernameAndPassword(Username, Password, CurrentUser))
		return true;
	else
		return false;
}

void Login()
{
	bool LoginFaild = false;

	string UserNmae, Password;

	do
	{
		system("cls");

		cout << "\n-----------------------------------\n";
		cout << "\tLogin Screen";
		cout << "\n-----------------------------------\n";


		if (LoginFaild)
		{
			cout << "Invlaid Username/Password!\n";
		}

		cout << "Enter UserName? ";
		cin >> UserNmae;

		cout << "Enter Password? ";
		cin >> Password;

		LoginFaild = !LoadUserInfo(UserNmae, Password);
	} while (LoginFaild);

	ShowMainMenue();
}

int main()
{
	Login();
	system("pause>0");
	return 0;
}


