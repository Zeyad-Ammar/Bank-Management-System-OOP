#pragma once
#include"MyClasses/clsInputValidate.h"
#include"clsPerson.h"
#include"MyClasses/clsString.h"
#include<string>
#include<vector>
#include<iostream>
#include<fstream>
#include"Global.h"



class clsBankClient :public clsPerson
{
private:
	enum class enMode
	{
		EmptyMode = 0, UpdatedMode,AddNewMode
	};

	
	enMode _Mode;
	string _AccountNumber;
	string _PinCode;
	double _AccountBalance;
	bool _signToDelete = 0;

	struct stTransferRecord;

	static string _convertObjectToLine(clsBankClient client) {
		vector<string> clientData(7);
		clientData[0] = client.FirstName;
		clientData[1] = client.SecondName;
		clientData[2] = client.Email;
		clientData[3] = client.Phone;
		clientData[4] = client.getAccountNumber();
		clientData[5] = clsUtili::encryptText( client.PinCode,4321);
		clientData[6] = to_string(client.AccountBalance);

		return clsString::joinString(clientData, "#//#");

	}

	static clsBankClient _convertLineToObject(string line, string separator = "#//#") {
		vector<string> ClientData = clsString::split(line,separator);

		return clsBankClient(enMode::UpdatedMode, ClientData[0], ClientData[1], ClientData[2], ClientData[3],  ClientData[4], clsUtili::dncryptText(ClientData[5], 4321), stod(ClientData[6]));

	}
	
	static clsBankClient _getEmptyClientObject() {
		return clsBankClient(enMode::EmptyMode, "", "", "", "", "", "", 0);
	}

	static vector<clsBankClient> _loadAllFileData() {
		vector<clsBankClient> vClientsData;
		fstream myFile;
		myFile.open("clients.txt", ios::in);
		if (myFile.is_open()) {
			string line;
			while (getline(myFile, line)) {
				vClientsData.push_back(_convertLineToObject(line));
			}

			myFile.close();
		}

		return vClientsData;
	}

	void _saveClientsDataToFile(vector<clsBankClient> vClientsData) {
		fstream myFile;

		myFile.open("clients.txt", ios::out);

		if (myFile.is_open()) {
			for (const clsBankClient& c : vClientsData) {
				if(!c._signToDelete)
				myFile << _convertObjectToLine(c) << endl;
			}
			myFile.close();
		}

	}


	void _update() {

		vector<clsBankClient> vClientsData = _loadAllFileData();

		for ( clsBankClient& c : vClientsData) {
			if (c.getAccountNumber() == _AccountNumber) {
				c = *this;
				break;
			}
		}

		_saveClientsDataToFile(vClientsData);


	}

	 static clsBankClient _getNewClientObject(string AccountNumber) {
		return clsBankClient(enMode::AddNewMode, "", "", "","", AccountNumber, "", 0);

	}

	void _addNew() {
		_addObjectToTheFile();
	}

	void _addObjectToTheFile() {
		fstream myFile;
		myFile.open("clients.txt", ios::app);

		if(myFile.is_open())
		myFile << _convertObjectToLine(*this) << endl;

		myFile.close();
	}

	string _createTransferRecord(clsBankClient destinationClient,double amount) {
		string line;
		string delim = "#//#";
		line += clsDate::dateToString(clsDate())+" - "+clsDate::getCurrentTime()+delim;
		line += this->getAccountNumber()+delim;
		line += destinationClient.getAccountNumber() + delim;
		line += to_string(amount)+delim;
		line += to_string(this->AccountBalance) + delim;
		line += to_string(destinationClient.AccountBalance)+delim;
		line += CurrentUser.userName;

		return line;

	}

	void _addTransferOperationToTheFile(clsBankClient destinationClient,double amount) {
		fstream myFile;
		myFile.open("transferLog.txt", ios::app | ios::out);

		if (myFile.is_open()) {
			myFile << _createTransferRecord(destinationClient, amount) << endl;
		}
		myFile.close();
	}

	static stTransferRecord _convertLineToTransferRecord(string line) {
		vector<string> recordData = clsString::split(line,"#//#");

		stTransferRecord record;
		record.dateTime = recordData[0];
		record.sourceAccountNumber = recordData[1];
		record.destinationAccountNumber = recordData[2];
		record.transferAmount = stod(recordData[3]);
		record.sourceBalance = stod(recordData[4]);
		record.destinationBalance = stod(recordData[5]);
		record.userUserName = recordData[6];
		return record;


	}
	
	static  vector<stTransferRecord> _getTransferFileRecords() {
		fstream myFile;
		myFile.open("transferLog.txt", ios::in);
		vector<stTransferRecord> transferFileRecords;
		if (myFile.is_open()) {
			string line;
			while (getline(myFile, line)) {
				transferFileRecords.push_back(_convertLineToTransferRecord(line));
			}

			myFile.close();
		}
		return transferFileRecords;
	}

public:
	
	struct stTransferRecord {
	

		string dateTime;
		string sourceAccountNumber;
		string destinationAccountNumber;
		double transferAmount;
		double sourceBalance;
		double destinationBalance;
		string userUserName;

	};
	

	clsBankClient(enMode Mode, string FirstName, string SecondName, string Email, string Phone, string AccountNumber, string PinCode, double AccountBalance)
		:clsPerson(FirstName, SecondName, Email, Phone)
	{
		_Mode = Mode;
		_AccountBalance = AccountBalance;
		_AccountNumber = AccountNumber;
		_PinCode = PinCode;
	}

	bool isEmptyMode() {
		return ( _Mode == enMode::EmptyMode);
	}

	string getAccountNumber() {
		return _AccountNumber;
	}

	double getAccountBalance() {
		return _AccountBalance;
	}

	void SetAccountBalance(double AccountBalance) {
	    if(AccountBalance>=0)
			_AccountBalance = AccountBalance;
	}

	__declspec(property(get = getAccountBalance, put = SetAccountBalance)) double AccountBalance;

	string getPinCode() {
		return _PinCode;
	}

	void SetPinCode(string PinCode) {
		if(PinCode.length()!=0)
		_PinCode = PinCode;
	}

	__declspec(property(get = getPinCode, put = SetPinCode)) string PinCode;

	static clsBankClient find(string AccountNumber) {
	
		fstream myFile;
		myFile.open("clients.txt", ios::in);//read mode;

		if (myFile.is_open()) {
			string line;
			while (getline(myFile, line)) {
				clsBankClient theClient =_convertLineToObject(line);
				if (theClient.getAccountNumber() == AccountNumber) {
					myFile.close();
					return theClient;
				}
					
			}

			myFile.close();
		}
		

		return _getEmptyClientObject();

	}

	static clsBankClient find(string AccountNumber,string PinCode) {

		fstream myFile;
		myFile.open("clients.txt", ios::in);//read mode;

		if (myFile.is_open()) {
			string line;
			while (getline(myFile, line)) {
				clsBankClient theClient = _convertLineToObject(line);
				if (theClient.getAccountNumber() == AccountNumber && theClient.PinCode == PinCode) {
					
					myFile.close();
					return theClient;
					
				}

			}

			myFile.close();
		}
		else {
			cout << "\nError :(\n";
		}

		return _getEmptyClientObject();

	}

	static bool isClientExist(string AccountNumber) {
		clsBankClient client = clsBankClient::find(AccountNumber);
		return (!client.isEmptyMode());
	}

	enum enSaveResults { svFaildEmptyObject = 0, svSucceeded = 1 ,svFaildExistObject};

	
	enSaveResults save() {
		switch (_Mode)
		{
		case clsBankClient::enMode::EmptyMode:
			return enSaveResults::svFaildEmptyObject;
			break;
		case clsBankClient::enMode::UpdatedMode:
			_update();
			return enSaveResults::svSucceeded;
			break;
		case clsBankClient::enMode::AddNewMode:
			if (isClientExist(_AccountNumber)) {
				return enSaveResults::svFaildExistObject;
			}
			else {
				_addNew();
				_Mode = enMode::UpdatedMode;
				return enSaveResults::svSucceeded;
			}

		default:
			break;
		}
	}

	static clsBankClient NewClient(string AccountNumber) {
		return _getNewClientObject(AccountNumber);
	}

	bool deleteClient() {
		
		vector<clsBankClient> vClientsData = _loadAllFileData();

		for (clsBankClient& c : vClientsData) {
			if (c._AccountNumber == _AccountNumber) {
				c._signToDelete = 1;
				break;
			}
		}

		_saveClientsDataToFile(vClientsData);

		*this = _getEmptyClientObject();
		return 1;
	}

	static vector<clsBankClient> getClientsList() {
		return _loadAllFileData();
	}

	static double getTotalBalance() {
		vector<clsBankClient> vClients = _loadAllFileData();
		double total = 0;
		for (clsBankClient& c : vClients) {
			total += c.AccountBalance;
		}

		return total;
	}

	bool makeDeposit(double depositAmount) {
		if (depositAmount > 0)
		{
			AccountBalance += depositAmount;
			save();
			return 1;
		}
		return 0;
	}

	bool makeWithdraw(double withdrawAmount) {
		if (withdrawAmount > 0&&withdrawAmount<=AccountBalance)
		{
			AccountBalance -= withdrawAmount;
			save();
			return 1;
		}
		return 0;
	}

	bool transfer(double amount, clsBankClient& destinationClient) {
		if (amount > this->AccountBalance)
			return 0;
		
		if (destinationClient.getAccountNumber() == this->getAccountNumber())
			return 0;

		makeWithdraw(amount);
		destinationClient.makeDeposit(amount);
		_addTransferOperationToTheFile(destinationClient, amount);
		return 1;

	}

	static vector<stTransferRecord> getTransferFileRecords() {
		return _getTransferFileRecords();
	}

};

