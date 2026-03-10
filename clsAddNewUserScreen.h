#pragma once
#include"clsScreenHeader.h"
#include<iostream>
#include<iomanip>
#include"MyClasses/clsInputValidate.h"
#include<cctype>

using namespace std;

class clsAddNewUserScreen:protected clsScreenHeader
{

private:
	static void _printUserCard(clsBankUser user) {
		cout << "\nUser Card";
		cout << "\n____________________________";
		cout << "\nFirstName : " << user.FirstName;
		cout << "\nSecondName : " << user.SecondName;
		cout << "\nFullName : " << user.fullName();
		cout << "\nEmail : " << user.Email;
		cout << "\nPhone : " << user.Phone;
		cout << "\nU.N : " << user.userName;
		cout << "\nPassword : " << user.password;
		cout << "\nPermission : " << user.permission;
		cout << "\n____________________________\n";
	}

	static void _readUserInfo(clsBankUser& user) {
		cout << "Enter the First Name: ";
		user.FirstName = clsInputValidate::readString();
		cout << "Enter the Last Name: ";
		user.SecondName = clsInputValidate::readString();
		cout << "Enter the Email: ";
		user.Email = clsInputValidate::readString();
		cout << "Enter the Phone: ";
		user.Phone = clsInputValidate::readString();
		/*cout << "Enter the User Name: ";
		user.userName = clsInputValidate::readString();*/
		cout << "Enter the Password: ";
		user.password = clsInputValidate::readString();
		cout << "Enter the Permission: ";
		user.permission = _readUserPermissions();






	}

	static int _readUserPermissions() {
		char answer = 'n';
		cout << "Are U want to give him All Permission? ";
		cin >> answer;
		if (tolower(answer) == 'y') {
			return (int)clsBankUser::enUserPermissions::ALL;
		}
		int permission = 0;
		cout << "Enter the Permissions :\n";
		cout << "Access client list ";
		cin >> answer;
		if (tolower(answer) == 'y') {
			permission += (int)clsBankUser::enUserPermissions::CLIENTLIST;
		}

		cout << "Access Add New Client ";
		cin >> answer;
		if (tolower(answer) == 'y') {
			permission += (int)clsBankUser::enUserPermissions::ADDNEWCLIENT;
		}

		cout << "Access Delete Client ";
		cin >> answer;
		if (tolower(answer) == 'y') {
			permission += (int)clsBankUser::enUserPermissions::DELETECLIENT;
		}

		cout << "Access Update Client ";
		cin >> answer;
		if (tolower(answer) == 'y') {
			permission += (int)clsBankUser::enUserPermissions::UPDATECLIENT;
		}


		cout << "Access Find Client ";
		cin >> answer;
		if (tolower(answer) == 'y') {
			permission += (int)clsBankUser::enUserPermissions::FINDCLIENT;
		}

		cout << "Access  Transaction Menu ";
		cin >> answer;
		if (tolower(answer) == 'y') {
			permission += (int)clsBankUser::enUserPermissions::TRANSACTIONS;
		}

		cout << "Access  Maanage Users Menu ";
		cin >> answer;
		if (tolower(answer) == 'y') {
			permission += (int)clsBankUser::enUserPermissions::MANAGEUSERS;
		}

		cout << "Access  Login Register Users Screen ";
		cin >> answer;
		if (tolower(answer) == 'y') {
			permission += (int)clsBankUser::enUserPermissions::LOGINREGISTER;
		}

		return permission;
	}

public:

	static void showAddNewUserScreen() {
		showScreenHeader("Add New User Screen");

		cout << "Enter the User Name: ";
		string userName = clsInputValidate::readString();

		while (clsBankUser::isUserExist(userName)) {
			cout << "This User Name is Exist Already, Enter another one: ";
			userName = clsInputValidate::readString();
		}

		clsBankUser user = clsBankUser::getNewUser(userName);

		_readUserInfo(user);

		clsBankUser::enSaveResult svResult = user.save();

		switch (svResult)
		{
		case clsBankUser::enSaveResult::svFAILEDEMPTYMODE:
			cout << "Save Failed Empty Mode :(\n";
			break;
		case clsBankUser::enSaveResult::svSUCCESSFULLY:
			cout << "Saved Successfully :) \n";
			_printUserCard(user);
			break;
		case clsBankUser::enSaveResult::svFAILEDEXISTUSER:
			cout << "Save Failed Exist User :(\n";
			break;
		default:
			break;
		}


	}

};

