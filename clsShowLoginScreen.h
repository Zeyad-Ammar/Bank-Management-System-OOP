#pragma once
#include<iostream>
using namespace std;
#include"MyClasses/clsInputValidate.h"
#include"clsMainScreen.h"
#include"clsScreenHeader.h"

class clsShowLoginScreen:protected clsScreenHeader
{

private:

	static string _readUserName() {
		string uName = clsInputValidate::readString();
		return uName;
	}

	static string _readPassword() {
		string password = clsInputValidate::readString();

		return password;
	}

public:

	static bool showLoginScreen() {

		showScreenHeader("Login Screen.");
		bool userNotFound = 0;
		short trys = 3;
		do{
			
			if (userNotFound) {
				cout<<"\nInvalid Username or Password :(\n";
				cout << "You Have " << trys << " trials to login.\n";
			}
		cout << "Enter The Username: ";
		string uName=_readUserName();
		cout << "Enter The Password: ";
		string password=_readPassword();

		CurrentUser = clsBankUser::find(uName, password);
		userNotFound =CurrentUser.isEmpty();
		trys--;
		} while (userNotFound&& trys >0);//while it empty loop

		if(userNotFound)
		{
			cout << "\nYou are Locked after 3 faild trials\n";
			return 0;
			
		}
		else {
			CurrentUser.addRecordToLoginRegisterFile();
			clsMainScreen::showMainMenuScreen();
			return 1;
		}

	}

};

