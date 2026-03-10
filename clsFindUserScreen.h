#pragma once

#include"MyClasses/clsInputValidate.h"
#include<iostream>
#include"clsScreenHeader.h"

using namespace std;


class clsFindUserScreen:protected clsScreenHeader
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


	static void showFindUserScreen() {
		showScreenHeader("Find User Screen");

		cout << "Enter the User Name: ";
		string userName = clsInputValidate::readString();

		while (!clsBankUser::isUserExist(userName)) {
			cout << "The User Name [ " << userName << " ] " << "is not Exist, Enter another one: ";
            userName = clsInputValidate::readString();

		}

		clsBankUser user = clsBankUser::find(userName);

		if (user.isEmpty()) {
			cout << "\nError, User Not Found :(\n";
			_printUserCard(clsBankUser::getEmptyUser());
		}
		else {
			cout << "\nFounded Successfully :) \n";
			_printUserCard(user);
		}
	}



};

