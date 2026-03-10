#pragma once
#include<iostream>
#include<vector>
#include<string>
#include"clsScreenHeader.h"
#include"clsPerson.h"
#include"MyClasses/clsString.h"

using namespace std;


class clsBankUser :public clsPerson
{private:
	enum class enMode
	{
		EMPTYMODE=1,UPDATEMODE,ADDNEWMODE
	};

	enMode _mode;
	string _userName;
	string _password;
	int _permission;

	bool _markedForDeleted = 0;

	static clsBankUser _convertLineToUserObject(string line) {
		vector<string> userData;

		userData = clsString::split(line, "#//#");

		return clsBankUser(enMode::UPDATEMODE, userData[0], userData[1], userData[2], userData[3], userData[4],clsUtili::dncryptText( userData[5],1234), stoi(userData[6]));

	}

	static vector<clsBankUser> _loadUsersListFromFile() {
		fstream myFile;
		vector<clsBankUser> vUsers;
		myFile.open("users.txt", ios::in | ios::out);
		if (myFile.is_open()) {
			string line;
			while (getline(myFile, line)) {
				vUsers.push_back(_convertLineToUserObject(line));
			}

			myFile.close();

		}

		return vUsers;
	}

	string _convertUserObjectToLine(clsBankUser user) {
		vector<string> userData(7);
		userData[0] = user.FirstName;
		userData[1] = user.SecondName;
		userData[2] = user.Email;
		userData[3] = user.Phone;
		userData[4] = user.userName;
		userData[5] =clsUtili::encryptText( user.password,1234);
		userData[6] = to_string(user.permission);

		return clsString::joinString(userData, "#//#");
	}

	void _addNewUser() {
		fstream myFile;
		myFile.open("users.txt", ios::app);
		if (myFile.is_open()) {
			
			string line = _convertUserObjectToLine(*this);
			myFile << line << endl;
			
		}
		myFile.close();

	}

	void _saveUsersDataToFile(vector<clsBankUser> vUsers) {
		fstream myFile;
		myFile.open("users.txt", ios::out);

		if (myFile.is_open()) {

			for (clsBankUser& user : vUsers) {
				string line = _convertUserObjectToLine(user);
				if(user._markedForDeleted==0)
				myFile << line << endl;
			}


		}
		myFile.close();
	}

	void _update() {
		vector<clsBankUser> vUsers = _loadUsersListFromFile();

		for (clsBankUser& u : vUsers) {
			if (u.userName == userName) {
				u = *this;
				break;
			}
		}

		_saveUsersDataToFile(vUsers);
	}

	

	void _addNewRecordLoginRegister() {
		fstream myFile;
		myFile.open("loginRegister.txt", ios::app | ios::out);

		if (myFile.is_open()) {
			myFile << _createLoginRecord() << endl;
		}

		myFile.close();
	}
	
	 string _createLoginRecord(string delim = "#//#") {
		string line;
		line += clsDate::dateToString(clsDate()) + " - ";
		line += clsDate::getCurrentTime() + delim;
		line += this->userName + delim;
		line +=clsUtili::encryptText( this->password,4321) + delim;
		line += to_string(this->permission);

		return line;
	}

	 struct stUserLoginRecord;

	 static stUserLoginRecord _convertLineToLoginRecod(string line) {
		 vector<string> userLoginData = clsString::split(line,"#//#");

		 stUserLoginRecord record;
		 record.date_time = userLoginData[0];
		 record.userName = userLoginData[1];
		 record.password =clsUtili::dncryptText( userLoginData[2],4321);
		 record.permission = stoi(userLoginData[3]);

		 return record;

	 }

	 static vector<stUserLoginRecord> _loadLoginResisterFile() {
		 fstream myFile;

		 myFile.open("loginRegister.txt", ios::in);
		 vector<stUserLoginRecord> vLoginRecords;
		 if (myFile.is_open()) {
			 
			 string line;
			 while (getline(myFile, line)) {
				 vLoginRecords.push_back(_convertLineToLoginRecod(line));
			 }
		 }
		 myFile.close();

		 return vLoginRecords;
	 }

public:

	struct stUserLoginRecord {
		string date_time;
		string userName;
		string password;
		int permission;
	};

	clsBankUser(enMode mode, string firstName, string lastName, string email, string phone, string userName, string password, int permission)
		:clsPerson(firstName, lastName, email, phone)
	{
		_mode = mode;
		_userName = userName;
		_password = password;
		_permission = permission;
	}


	bool isEmpty() {
		return (_mode == enMode::EMPTYMODE);
	}

	void setUserName(string userName) {
		if (userName != "")
			_userName = userName;
	}

	string getUserName() {
		return _userName;
	}

	__declspec(property(get = getUserName, put = setUserName)) string userName;

	void setPassword(string password) {
		if (password != "")
			_password = password;
	}

	string getPassword() {
		return _password;
	}

	__declspec(property(get = getPassword, put = setPassword)) string password;


	void setPermission(int permission) {
			_permission = permission;
	}

	int getPermission() {
		return _permission;
	}

	__declspec(property(get = getPermission, put = setPermission)) int permission;

	bool isMarkedForDeleted() {
		return _markedForDeleted;
	}


	static vector<clsBankUser> getUsersList() {
		return _loadUsersListFromFile();
	}


	 enum   enUserPermissions
	{
		ALL = -1,	CLIENTLIST = 1, ADDNEWCLIENT = 2, DELETECLIENT = 4, UPDATECLIENT = 8, FINDCLIENT = 16, TRANSACTIONS = 32, MANAGEUSERS = 64,LOGINREGISTER=128
	};

	static clsBankUser getNewUser(string userName) {
		return clsBankUser(enMode::ADDNEWMODE, "", "", "", "", userName, "", 0);
	}

	static clsBankUser getEmptyUser() {
		return clsBankUser(enMode::EMPTYMODE, "", "", "", "", "", "", 0);
	}

	static clsBankUser find(string userName) {

		vector<clsBankUser> vUsers = _loadUsersListFromFile();// will take more time if the user in the first and u 
		//have many users to search in
	

		for (clsBankUser &user : vUsers) {

			if (user.userName == userName) {

				return user;

			}

		}

		return getEmptyUser();

	}
	static clsBankUser find(string userName,string password) {

		vector<clsBankUser> vUsers = _loadUsersListFromFile();// will take more time if the user in the first and u 
		//have many users to search in


		for (clsBankUser& user : vUsers) {

			if (user.userName == userName&&user.password==password) {

				return user;

			}

		}

		return getEmptyUser();

	}
	static bool isUserExist(string userName) {

		return !find(userName).isEmpty();

	}

	enum class enSaveResult
	{
		svFAILEDEMPTYMODE=1,svSUCCESSFULLY,svFAILEDEXISTUSER
	};

	 enSaveResult save() {

		switch (_mode)
		{
		case clsBankUser::enMode::EMPTYMODE:
			return enSaveResult::svFAILEDEMPTYMODE;
			break;
		case clsBankUser::enMode::UPDATEMODE:
			_update();
			return enSaveResult::svSUCCESSFULLY;
			break;
		case clsBankUser::enMode::ADDNEWMODE:
			if (isUserExist(userName)) 
				return enSaveResult::svFAILEDEXISTUSER;
			
			
			_addNewUser();
			_mode = enMode::UPDATEMODE;
			return enSaveResult::svSUCCESSFULLY;
		
			break;
		default:
			break;
		}

	}


	 bool deleteUser() {
		 if (_mode == enMode::EMPTYMODE)
			 return 0;

		 vector<clsBankUser> vUsers = _loadUsersListFromFile();
		 for (clsBankUser& user : vUsers) {
			 if (user.userName == userName) {
				 user._markedForDeleted = 1;
				 break;
			 }
		 }

		 _saveUsersDataToFile(vUsers);

		 *this = getEmptyUser();

		 return 1;
	 }

	 bool checkAccessPermission(enUserPermissions Permission) {

		 if (Permission == enUserPermissions::ALL)return 1;

		 if ((Permission & this->permission) == Permission)return 1;

		 return 0;
	 }

	 
	  void addRecordToLoginRegisterFile() {
		 _addNewRecordLoginRegister();
	 }

	  static vector<stUserLoginRecord> getLoginRegisterRecords() {
		  return _loadLoginResisterFile();
	  }
};

