#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>

using namespace std;
const string ClientsFileName = "Clients.txt";
const string Usersname = "Users.txt";

void ShowMainMenue();
void MenueTransaction();
void GoBackToTransactionMenue();
void ShowUserMenue();
void Login();
void DenyAccessMessage();




struct sClient
{
	string AccountNumber;
	string PinCode;
	string Name;
	string Phone;
	double AccountBalance;
	bool MarkForDelete = false;
};
struct Users
{
	string UserName;
	string Password;
	int Permissions;
};
Users CurrentUser;



enum enMainMenueOptions
{
	eListClients = 1, eAddNewClient = 2,
	eDeleteClient = 3, eUpdateClient = 4,
	eFindClient = 5, eExit = 8, eTransaction = 6, eMangeUser = 7
};
enum enUserOptions
{
	eAddNewUser = 1, eDeleteUser = 2,
	eUpdateUser = 3, eListUsers = 4,
	eBackToMainMenue = 5
};
enum enTransactionOptions
{
	eDeposit = 1, eWithdraw = 2,
	eBalance = 3,
	eTotalBalanc = 4,
	eBackToTransactionMenue = 5
};
enum enPermissions
{
	eaddClient = -1, edeleteClient = 1,
	eupdateClient = 2, efindClient = 4,
	etransaction = 8, emangeUser = 16,
	elistClients = 32
};





bool CheckAccessPermission(enPermissions Permission);
short ReadTransactionOption()
{
	short Choice = 0;
	cout << "\n\nChoose what do you want to do? [1 to 4] ? ";
	cin >> Choice;
	return Choice;
}
short ReadMainMenueOption()
{
	short Choice = 0;
	cout << "\n\nChoose what do you want to do? [1 to 8] ? ";
	cin >> Choice;
	return Choice;
}
short ReadUserMenueOption()
{
	short Choice = 0;
	cout << "\n\nChoose what do you want to do? [1 to 5] ? ";
	cin >> Choice;
	return Choice;
}
void GoBackToMainMenue()
{
	cout << "\nPress any key to go back to Main Menue...";
	system("pause>0");
	ShowMainMenue();
}


vector<string> SplitString(string S, string delim) {
	vector<string> vString;
	int pos = 0;
	string sWord;
	while ((pos = S.find(delim)) != string::npos) {
		sWord = S.substr(0, pos);
		vString.push_back(sWord);
		S.erase(0, pos + delim.length());
	}
	vString.push_back(S);
	return vString;
}
sClient ConvertLineToRecord(string Line, string delim = "#//#") {
	sClient Client;
	vector<string> vString = SplitString(Line, delim);
	Client.AccountNumber = vString[0];
	Client.PinCode = vString[1];
	Client.Name = vString[2];
	Client.Phone = vString[3];
	Client.AccountBalance = stod(vString[4]);
	return Client;
}
Users ConvertLineToRecordUser(string Line, string delim = "#//#") {
	Users User;
	vector<string> vString = SplitString(Line, delim);
	User.UserName = vString[0];
	User.Password = vString[1];
	User.Permissions = stoi(vString[2]);
	return User;
}
string ConvertRecordToLineUser(Users User, string delim = "#//#") {
	string Line = "";
	Line += User.UserName + delim;
	Line += User.Password + delim;
	Line += to_string(User.Permissions);
	return Line;
}
string ConvertRecordToLine(sClient Client, string delim = "#//#") {
	string Line = "";
	Line += Client.AccountNumber + delim;
	Line += Client.PinCode + delim;
	Line += Client.Name + delim;
	Line += Client.Phone + delim;
	Line += to_string(Client.AccountBalance);
	return Line;
}
vector<Users> LoadUsersFromFile(string UsersFileName) {
	vector<Users> vUsers;
	fstream MyFile;
	MyFile.open(UsersFileName, ios::in);
	if (MyFile.is_open())
	{
		string Line;
		while (getline(MyFile, Line))
		{
			Users User = ConvertLineToRecordUser(Line);
			vUsers.push_back(User);
		}
		MyFile.close();
	}
	return vUsers;
}
void LoadUsersToFile(string UsersFileName, string delim, vector<Users> vUsers) {
	fstream MyFile;
	MyFile.open(UsersFileName, ios::out);
	if (MyFile.is_open())
	{
		string Line;
		for (Users User : vUsers)
		{
			Line = ConvertRecordToLineUser(User, delim);
			MyFile << Line << endl;
		}
		MyFile.close();
	}
}

vector<sClient> LoadClientsFromFile(string ClientsFileName) {
	vector<sClient> vClients;
	fstream MyFile;
	MyFile.open(ClientsFileName, ios::in);
	if (MyFile.is_open())
	{
		string Line;
		while (getline(MyFile, Line))
		{
			sClient Client = ConvertLineToRecord(Line);
			vClients.push_back(Client);
		}
		MyFile.close();

	}
	return vClients;
}
void AddDataLineToFile(string FileName, string  stDataLine)
{
	fstream MyFile;
	MyFile.open(FileName, ios::out | ios::app);

	if (MyFile.is_open())
	{

		MyFile << stDataLine << endl;

		MyFile.close();
	}
}
void LoadClientsToFile(string ClientsFileName, string delim, vector<sClient> vClients) {
	fstream MyFile;
	MyFile.open(ClientsFileName, ios::out);
	if (MyFile.is_open())
	{
		string Line;
		for (sClient Client : vClients)
		{
			if (Client.MarkForDelete == false) {
				Line = ConvertRecordToLine(Client, delim);
				MyFile << Line << endl;
			}
		}
		MyFile.close();
	}
}
void PrintCardOfClient(sClient Client) {
	cout << "\nClient Card\n";
	cout << "=====================\n";
	cout << "Account Number : " << Client.AccountNumber << endl;
	cout << "Pin Code      : " << Client.PinCode << endl;
	cout << "Name          : " << Client.Name << endl;
	cout << "Phone         : " << Client.Phone << endl;
	cout << "Account Balance: " << Client.AccountBalance << endl;
	cout << "=====================\n";
}
void PrintClients() {
	if (!CheckAccessPermission(elistClients)) {
		DenyAccessMessage();

		return;
	}
	vector<sClient>	vClients = LoadClientsFromFile(ClientsFileName);
	cout << "\n\t\t\t\tClient List (" << vClients.size() << ") Client(s).\n";
	cout << "\n\t\t\t\t========================\n";
	cout << "\n_\n";
	cout << "| " << left << setw(15) << "Account Number";
	cout << "| " << left << setw(10) << "Pin Code";
	cout << "| " << left << setw(30) << "Name";
	cout << "| " << left << setw(15) << "Phone";
	cout << "| " << left << setw(15) << "Account Balance";
	cout << "\n-------------------------------------------------------------------------------------\n";
	for (sClient Client : vClients)
	{
		if (Client.MarkForDelete == false) {
			cout << "| " << left << setw(15) << Client.AccountNumber;
			cout << "| " << left << setw(10) << Client.PinCode;
			cout << "| " << left << setw(30) << Client.Name;
			cout << "| " << left << setw(15) << Client.Phone;
			cout << "| " << left << setw(15) << Client.AccountBalance;
			cout << "\n-------------------------------------------------------------------------------------\n";
		}
	}
}
bool ClientExistsByAccountNumber(string AccountNumber, string FileName) {
	vector<sClient> vClients = LoadClientsFromFile(FileName);
	for (sClient Client : vClients)
	{
		if (Client.AccountNumber == AccountNumber && Client.MarkForDelete == false) {
			return true;
		}
	}
	return false;

}
sClient ReadNewClient() {
	sClient Client;
	cout << "\nEnter Account Number? ";
	cin >> Client.AccountNumber;
	while (ClientExistsByAccountNumber(Client.AccountNumber, ClientsFileName))
	{
		cout << "\nClient with [" << Client.AccountNumber << "] already exists, enter another Account Number? ";
		cin >> Client.AccountNumber;

	}
	cout << "Enter Pin Code? ";
	cin >> Client.PinCode;
	cout << "Enter Name? ";

	getline(cin >> ws, Client.Name);
	cout << "Enter Phone? ";
	cin >> Client.Phone;
	cout << "Enter Account Balance? ";
	cin >> Client.AccountBalance;
	return Client;


}
void AddNewClient() {
	sClient Client;
	Client = ReadNewClient();
	string Line = ConvertRecordToLine(Client);
	AddDataLineToFile(ClientsFileName, Line);


}
void AddClients() {
	if (!CheckAccessPermission(eaddClient)) {
		DenyAccessMessage();
		return;
	}
	char AddMore = 'Y';
	do {
		system("cls");
		cout << "\n\t\t\t\tAdd New Client.\n";
		cout << "\n\t\t\t\t========================\n";
		AddNewClient();
		cout << "\nClient Added Successfully, do you want to add more clients? [Y/N]? ";
		cin >> AddMore;
	} while (toupper(AddMore) == 'Y');

}
string ReadAccountNumber() {
	string AccountNumber = "";
	cout << "\nEnter Account Number? ";
	cin >> AccountNumber;
	return AccountNumber;
}
void DeleteClient(vector<sClient>& vClients, string AccountNumber) {
	for (sClient& Client : vClients)
	{
		if (Client.AccountNumber == AccountNumber && Client.MarkForDelete == false) {
			PrintCardOfClient(Client);
			char Confirm = 'N';
			cout << "\nAre you sure you want to delete this client? [Y/N]? ";
			cin >> Confirm;
			if (toupper(Confirm) == 'Y') {
				Client.MarkForDelete = true;
				LoadClientsToFile(ClientsFileName, "#//#", vClients);
				cout << "\nClient Deleted Successfully.\n";
				return;
			}
			else {
				cout << "\nOperation Cancelled.\n";
				return;
			}
		}
	}
	cout << "\nClient with Account Number [" << AccountNumber << "] not found.\n";
}
void DeleteClient() {
	if (!CheckAccessPermission(edeleteClient)) {
		DenyAccessMessage();
	
		return;
	}
	cout << "\n\t\t\t\tDelete Client.\n";
	cout << "\n\t\t\t\t========================\n";
	vector<sClient> vClients = LoadClientsFromFile(ClientsFileName);
	string AccountNumber = ReadAccountNumber();
	DeleteClient(vClients, AccountNumber);


}
void UpdateClient(vector<sClient>& vClients, string AccountNumber) {
	for (sClient& Client : vClients)
	{
		if (Client.AccountNumber == AccountNumber && Client.MarkForDelete == false) {
			PrintCardOfClient(Client);
			char Confirm = 'N';
			cout << "\nAre you sure you want to update this client? [Y/N]? ";
			cin >> Confirm;
			if (toupper(Confirm) == 'Y') {
				sClient UpdatedClient = ReadNewClient();
				Client.PinCode = UpdatedClient.PinCode;
				Client.Name = UpdatedClient.Name;
				Client.Phone = UpdatedClient.Phone;
				Client.AccountBalance = UpdatedClient.AccountBalance;
				LoadClientsToFile(ClientsFileName, "#//#", vClients);
				cout << "\nClient Updated Successfully.\n";
				return;
			}
			else {
				cout << "\nOperation Cancelled.\n";
				return;
			}
		}
	}
	cout << "\nClient with Account Number [" << AccountNumber << "] not found.\n";
}
void UpDateClient() {
	if (!CheckAccessPermission(eupdateClient)) {
		DenyAccessMessage();
		return;
	}
	cout << "\t\t Update Client \n\n ";
	vector<sClient> vClients = LoadClientsFromFile(ClientsFileName);
	string AccountNumber = ReadAccountNumber();
	UpdateClient(vClients, AccountNumber);


}
void FindClient() {
	if (!CheckAccessPermission(efindClient)) {
		DenyAccessMessage();
		return;
	}
	vector<sClient> vClients = LoadClientsFromFile(ClientsFileName);
	string AccountNumber = "";
	cout << "\nEnter Account Number? ";
	cin >> AccountNumber;
	for (sClient& Client : vClients)
	{
		if (Client.AccountNumber == AccountNumber && Client.MarkForDelete == false) {
			PrintCardOfClient(Client);
			return;
		}
	}
	cout << "\nClient with Account Number [" << AccountNumber << "] not found.\n";
}

void ShowEndMessage() {
	cout << "\n\n\t\t\tThank you for using our system.\n";
}
bool FindClientByAccountNumber(string AccountNumber, vector<sClient> vClients, sClient& Client) {
	for (sClient& C : vClients)
	{
		if (C.AccountNumber == AccountNumber && C.MarkForDelete == false) {
			Client = C;
			return true;
		}
	}
	return false;
}
void DepositeBalnce(vector<sClient>& v, string Account, double Amount) {
	for (sClient& Client : v)
	{
		if (Client.AccountNumber == Account && Client.MarkForDelete == false) {
			PrintCardOfClient(Client);
			Client.AccountBalance += Amount;
			LoadClientsToFile(ClientsFileName, "#//#", v);
			cout << "\nAmount Deposited Successfully.\n";
			PrintCardOfClient(Client);
			return;
		}
	}
	cout << "\nClient with Account Number [" << Account << "] not found.\n";
}
void DepositeAmount() {
	cout << "\n\t\t\t\tDeposite Amount.\n";
	cout << "\n\t\t\t\t========================\n";
	vector<sClient> vClients = LoadClientsFromFile(ClientsFileName);
	string AccountNumber = ReadAccountNumber();
	sClient Client;
	while (!FindClientByAccountNumber(AccountNumber, vClients, Client))
	{
		cout << "\nClient with Account Number [" << AccountNumber << "] not found.\n";
		AccountNumber = ReadAccountNumber();

	}
	PrintCardOfClient(Client);
	double Amount = 0;
	cout << "\nEnter Amount to Deposite? ";
	cin >> Amount;
	DepositeBalnce(vClients, AccountNumber, Amount);





}

void WithdrawAmount() {
	cout << "\n\t\t\t\tWithdraw Amount.\n";
	cout << "\n\t\t\t\t========================\n";
	vector<sClient> vClients = LoadClientsFromFile(ClientsFileName);
	string AccountNumber = ReadAccountNumber();
	sClient Client;
	while (!FindClientByAccountNumber(AccountNumber, vClients, Client))
	{
		cout << "\nClient with Account Number [" << AccountNumber << "] not found.\n";
		AccountNumber = ReadAccountNumber();
	}
	PrintCardOfClient(Client);
	double Amount = 0;
	cout << "\nEnter Amount to Withdraw? ";
	cin >> Amount;
	while (Amount > Client.AccountBalance)
	{
		cout << "\nAmount to withdraw exceeds account balance, enter another amount? ";
		cin >> Amount;

	}
	DepositeBalnce(vClients, AccountNumber, -Amount);

}
void CheckBalance() {
	vector<sClient> vClients = LoadClientsFromFile(ClientsFileName);
	string AccountNumber = ReadAccountNumber();
	for (sClient& Client : vClients)
	{
		if (Client.AccountNumber == AccountNumber && Client.MarkForDelete == false) {
			cout << "\n----------------------------------\n";
			cout << " Client Name     : " << Client.Name << endl;
			cout << " Account Number  : " << Client.AccountNumber << endl;
			cout << " Current Balance : " << Client.AccountBalance << endl;
			cout << "----------------------------------\n";
			return;
		}
	}
	cout << "\nClient with Account Number [" << AccountNumber << "] not found.\n";
}
void TotalBalance() {
	cout << "\n\t\t\t\tTotal Balance of All Clients.\n";
	cout << "\n\t\t\t\t========================\n";
	vector<sClient> vClients = LoadClientsFromFile(ClientsFileName);
	double TotalBalance = 0;
	cout << "|" << left << setw(15) << "Account Number";
	cout << "|" << left << setw(30) << "Name";
	cout << "|" << left << setw(15) << "Account Balance";
	cout << "\n-----------------------------------------------------\n";
	for (sClient& Client : vClients)
	{
		if (Client.MarkForDelete == false) {
			TotalBalance += Client.AccountBalance;
			cout << "|" << left << setw(15) << Client.AccountNumber;
			cout << "|" << left << setw(30) << Client.Name;
			cout << "|" << left << setw(15) << Client.AccountBalance;
			cout << "\n-----------------------------------------------------\n";
		}
	}
	cout << "\nTotal Balance of All Clients: " << TotalBalance << endl;

}

void PerformTransactionOption(enTransactionOptions TransactionOption) {
	if (!CheckAccessPermission(etransaction)) {
		DenyAccessMessage();
		return;
	}
	vector<sClient> vClients = LoadClientsFromFile(ClientsFileName);
	switch (TransactionOption)
	{
	case eDeposit:
		system("cls");
		DepositeAmount();
		GoBackToTransactionMenue();
		break;
	case eWithdraw:
		system("cls");
		WithdrawAmount();
		GoBackToTransactionMenue();

		break;
	case eBalance:
		system("cls");
		CheckBalance();
		GoBackToTransactionMenue();
		break;
	case eTotalBalanc:
		system("cls");
		TotalBalance();
		GoBackToTransactionMenue();
		break;

	case eBackToTransactionMenue:
		system("cls");
		ShowMainMenue();
		break;
	default:
		cout << "\nInvalid Option, Try Again.\n";
		break;
	}

}
void GoBackToTransactionMenue()
{
	cout << "\nPress any key to go back to Transaction Menue...";
	system("pause>0");
	MenueTransaction();
	PerformTransactionOption((enTransactionOptions)ReadTransactionOption());
}


void PerformMainMenueOption(enMainMenueOptions MainMenueOption) {
	vector<sClient> vClients = LoadClientsFromFile(ClientsFileName);
	switch (MainMenueOption)
	{
	case eListClients:
		system("cls");
		PrintClients();
		GoBackToMainMenue();
		break;
	case eAddNewClient:
		system("cls");
		AddClients();
		GoBackToMainMenue();
		break;
	case eDeleteClient:
		system("cls");
		DeleteClient();
		GoBackToMainMenue();
		break;
	case eUpdateClient:
		system("cls");
		UpDateClient();
		GoBackToMainMenue();
		break;
	case eFindClient:
		system("cls");
		FindClient();
		GoBackToMainMenue();
		break;
	case eTransaction:
		system("cls");
		MenueTransaction();
		PerformTransactionOption((enTransactionOptions)ReadTransactionOption());
		break;
	case eMangeUser:
		system("cls");
		ShowUserMenue();
		break;
	case eExit:
		system("cls");
		Login();
		exit(0);
		break;
	default:
		cout << "\nInvalid Option, Try Again.\n";
		break;
	}

}
bool FindUserByUserName(string UserName, string Username) {
	vector<Users> vUsers = LoadUsersFromFile(Usersname);
	for (Users User : vUsers)
	{
		if (User.UserName == UserName) {
			return true;
		}
	}
	return false;


}
int ReadPermissions() {
	int Permissions = 0;
	char Choice = 'N';
	cout << "\n do you want full access [Y,y] \n";
	cin >> Choice;
	if (Choice == 'Y' || Choice == 'y')
		Permissions = -1;
	else {
		cout << "\n do you want to add client [Y,y] \n";
		cin >> Choice;
		if (Choice == 'Y' || Choice == 'y')
			Permissions += eaddClient;
		cout << "\n do you want to delete client [Y,y] \n";
		cin >> Choice;
		if (Choice == 'Y' || Choice == 'y')
			Permissions += edeleteClient;
		cout << "\n do you want to update client [Y,y] \n";
		cin >> Choice;
		if (Choice == 'Y' || Choice == 'y')
			Permissions += eupdateClient;
		cout << "\n do you want to find client [Y,y] \n";
		cin >> Choice;
		if (Choice == 'Y' || Choice == 'y')
			Permissions += efindClient;
		cout << "\n do you want to transaction [Y,y] \n";
		cin >> Choice;
		if (Choice == 'Y' || Choice == 'y')
			Permissions += etransaction;
		cout << "\n do you want to mange user [Y,y] \n";
		cin >> Choice;
		if (Choice == 'Y' || Choice == 'y')
			Permissions += emangeUser;
		cout << "\n do you want to list clients [Y,y] \n";
		cin >> Choice;
		if (Choice == 'Y' || Choice == 'y')
			Permissions += elistClients;
	}
	return Permissions;


}
void DenyAccessMessage() {
	cout << "\n=====================================\n";
	cout << "\nYou don't have permission to perform this action.\n";
	cout << "\n=====================================\n";
}
bool CheckAccessPermission(enPermissions Permission) {
	if (CurrentUser.Permissions == -1)
		return true;
	if ((CurrentUser.Permissions & Permission) == Permission)
		return true;
	return false;
}
void AddUser() {
	Users User;
	cout << "\nEnter User Name? ";
	cin >> User.UserName;
	while (FindUserByUserName(User.UserName, Usersname))
	{
		cout << "\nUser with [" << User.UserName << "] already exists, enter another User Name? ";
		cin >> User.UserName;
	}
	cout << "Enter Password? ";
	cin >> User.Password;
	User.Permissions = ReadPermissions();
	string Line = ConvertRecordToLineUser(User);
	AddDataLineToFile(Usersname, Line);

}

void MenueTransaction() {
	system("cls");
	cout << "\n\t\t\t\tTransaction.\n";
	cout << "\n\t\t\t\t========================\n";
	cout << "\n[1] Deposit.\n";
	cout << "\n[2] Withdraw.\n";
	cout << "\n[3] Check Balance.\n";
	cout << "\n[4] Total Balance of All Clients.\n";
	cout << "\n[5] Back to Main Menue.\n";
	cout << "\n\t\t\t\t========================\n";

}
void ShowMainMenue() {
	system("cls");
	cout << "\n\t\tClient Management System\n";
	cout << "\n\==========================================\n";
	cout << "\n\t[1] List Clients.";
	cout << "\n\t[2] Add New Client.";
	cout << "\n\t[3] Delete Client.";
	cout << "\n\t[4] Update Client.";
	cout << "\n\t[5] Find Client.";
	cout << "\n\t[6] Transaction. ";
	cout << "\n\t[7] Mange User. ";
	cout << "\n\t[8] Exit.";
	cout << "\n\==========================================\n";

	PerformMainMenueOption((enMainMenueOptions)ReadMainMenueOption());
}
void PrintUser(Users User) {
	cout << "\nUser Card\n";
	cout << "=====================\n";
	cout << "User Name   : " << User.UserName << endl;
	cout << "Password    : " << User.Password << endl;
	cout << "Permissions : " << User.Permissions << endl;
	cout << "=====================\n";
}
string ReadUserName() {
	string UserName = "";
	cout << "\nEnter User Name? ";
	cin >> UserName;
	return UserName;
}
void DeleteUser(vector<Users>& vUsers, string UserName) {
	for (auto it = vUsers.begin(); it != vUsers.end(); ++it)
	{
		if (it->UserName == UserName)
		{
			PrintUser(*it);
			char Confirm = 'N';
			cout << "\nAre you sure you want to delete this user? [Y/N]? ";
			cin >> Confirm;
			if (toupper(Confirm) == 'Y') {
				vUsers.erase(it); // امسح العنصر من الفكتور
				LoadUsersToFile(Usersname, "#//#", vUsers);
				cout << "\nUser Deleted Successfully.\n";
				return;
			}
			else {
				cout << "\nOperation Cancelled.\n";
				return;
			}
		}
	}

}
void DeleteUser() {
	cout << "\n\t\t\t\tDelete User.\n";
	cout << "\n\t\t\t\t========================\n";
	vector<Users> vUsers = LoadUsersFromFile(Usersname);
	string UserName = ReadUserName();
	DeleteUser(vUsers, UserName);
}
void UpdateUser(vector<Users>& vUsers, string UserName) {
	for (Users& User : vUsers)
	{
		if (User.UserName == UserName) {
			PrintUser(User);
			char Confirm = 'N';
			cout << "\nAre you sure you want to update this user? [Y/N]? ";
			cin >> Confirm;
			if (toupper(Confirm) == 'Y') {
				Users UpdatedUser;
				cout << "\nEnter New Password? ";
				cin >> UpdatedUser.Password;
				cout << "Enter New Permissions? ";
				cin >> UpdatedUser.Permissions;
				User.Password = UpdatedUser.Password;
				User.Permissions = UpdatedUser.Permissions;
				LoadUsersToFile(Usersname, "#//#", vUsers);
				cout << "\nUser Updated Successfully.\n";
				return;
			}
			else {
				cout << "\nOperation Cancelled.\n";
				return;
			}
		}
	}
	cout << "\nUser with User Name [" << UserName << "] not found.\n";
}




void UpdateUser() {
	cout << "\t\t Update User \n\n ";
	vector<Users> vUsers = LoadUsersFromFile(Usersname);
	string UserName = ReadUserName();
	UpdateUser(vUsers, UserName);
}

void ListUsers() {
	vector<Users>	vUsers = LoadUsersFromFile(Usersname);
	cout << "\n\t\t\t\tUser List (" << vUsers.size() << ") User(s).\n";
	cout << "\n\t\t\t\t========================\n";
	cout << "\n_\n";
	cout << "| " << left << setw(20) << "User Name";
	cout << "| " << left << setw(20) << "Password";
	cout << "| " << left << setw(15) << "Permissions";
	cout << "\n-----------------------------------------------------\n";
	for (Users User : vUsers)
	{
		cout << "| " << left << setw(20) << User.UserName;
		cout << "| " << left << setw(20) << User.Password;
		cout << "| " << left << setw(15) << User.Permissions;
		cout << "\n-----------------------------------------------------\n";
	}
}
void GoBackToUserMenue()
{
	cout << "\nPress any key to go back to User Menue...";
	system("pause>0");
	ShowUserMenue();
}

void PerformUserMenueOption(enUserOptions UserOption) {
	vector<Users> vUsers = LoadUsersFromFile("Users.txt");
	switch (UserOption)
	{
	case eAddNewUser:
		system("cls");
		AddUser();
		GoBackToUserMenue();
		break;
	case eDeleteUser:
		system("cls");
		DeleteUser();
		GoBackToUserMenue();

		break;
	case eUpdateUser:
		system("cls");
		UpdateUser();
		GoBackToUserMenue();
		break;
	case eListUsers:
		system("cls");
		ListUsers();
		GoBackToUserMenue();

		break;
	case eBackToMainMenue:
		system("cls");
		ShowMainMenue();
		break;
	default:
		cout << "\nInvalid Option, Try Again.\n";
		break;
	}
}
void ShowUserMenue() {
	if (!CheckAccessPermission(emangeUser)) {
		DenyAccessMessage();
		GoBackToMainMenue();
		return;
	}
	system("cls");
	cout << "\n\t\tUser Management System\n";
	cout << "\n\==========================================\n";
	cout << "\n\t[1] Add New User.";
	cout << "\n\t[2] Delete User.";
	cout << "\n\t[3] Update User.";
	cout << "\n\t[4] List Users.";
	cout << "\n\t[5] Back to Main Menue.";
	cout << "\n\==========================================\n";
	PerformUserMenueOption((enUserOptions)ReadUserMenueOption());
}
bool findUserByUserNameAndPassword(string UserName, string Password, Users& User) {
	vector<Users> vUsers = LoadUsersFromFile(Usersname);
	for (Users& U : vUsers)
	{
		if (U.UserName == UserName && U.Password == Password) {
			User = U;
			CurrentUser = U;
			return true;
			
		}
	}
	return false;
}
bool LoaduserInfo(string UserName, string Password) {
	if(findUserByUserNameAndPassword(UserName,Password,CurrentUser))
		return true;
	else
		return false;
}
void Login() {
	bool LoginSuccess = false;
	string UserName = "";
	string Password = "";
	do {
		system("cls");
		cout << "\n\t\tLogin to the System\n";
		cout << "\n\==========================================\n";
		cout << "\nEnter User Name? ";
		cin >> UserName;
		cout << "Enter Password? ";
		cin >> Password;
		LoginSuccess = !LoaduserInfo(UserName,Password);
	} while (LoginSuccess);
	ShowMainMenue();
}




int main()

{

	Login();
	system("pause>0");
	return 0;
} 