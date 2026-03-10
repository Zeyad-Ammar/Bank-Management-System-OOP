#pragma once
#include"clsScreenHeader.h"
#include"MyClasses/clsInputValidate.h"
#include<iostream>
#include<iomanip>

class clsDeleteUserScreen:protected clsScreenHeader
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


public:

	static void showDeleteUserScreen() {
		clsScreenHeader::showScreenHeader("Delete User Screen");

		cout << "Enter The User Name: ";
		string userName = clsInputValidate::readString();

		while (!clsBankUser::isUserExist(userName)) {
			cout << "The User Name [ "<<userName << " ] " << "not Exist, Enter another one: ";
			userName = clsInputValidate::readString();
		}

		clsBankUser user = clsBankUser::find(userName);

		if (user.isEmpty()) {
			cout << "Error user Not Founded :(\n";
		}
		else {
			_printUserCard(user);

			cout << "Are U sure To Delete This User? ";
			char answer = 'n'; cin >> answer;

			if (tolower(answer) == 'y') {

				if (user.deleteUser()) {
					cout << "Deleted Successfully :)\n";
					_printUserCard(user);
				}
				else {
					cout << "Error :(\n";
				}
			}
		}


	}




};

