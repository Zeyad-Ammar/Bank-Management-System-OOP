#pragma once
#include<iostream>
#include<string>
#include<vector>
#include"MyClasses/clsString.h"
#include"clsBankUser.h"
#include"clsScreenHeader.h"
using namespace std;

class clsLoginRegisterScreen:protected clsScreenHeader
{
private:
	static void _printListHeader() {
		cout<<endl<< left <<setw(20)<<"" << "_____________________________________________________________________________________\n";
		cout<<setw(20)<<"" << "| " << setw(30) << "Date/Time" <<
			"| " << setw(15) << "UserName" <<
			"| " << setw(15) << "Password" <<
			"| " << setw(15) << "Permission";
		cout <<endl<< setw(20) << "" << "_____________________________________________________________________________________\n\n";


	}
	static void _PrintRecord(clsBankUser::stUserLoginRecord record) {

		

		cout<< left<< setw(20) << ""<< "| "<< setw(30) << record.date_time <<
			"| " << setw(15) << record.userName  <<
			"| " << setw(15) << record.password <<
			"| " << setw(15) << record.permission << endl;
		

	}

public:

	static void showLoginRegisterScreen() {

		if (!checkAccessRights(clsBankUser::enUserPermissions::LOGINREGISTER)) {
			return; //if it not have the permissions end the excution
		}

		vector<clsBankUser::stUserLoginRecord> loginFileRecords = clsBankUser::getLoginRegisterRecords();

		showScreenHeader("Login Register List Screen", "(" + to_string(loginFileRecords.size()) + ")" + " Record(s).");

		_printListHeader();
		for (clsBankUser::stUserLoginRecord s : loginFileRecords)
			_PrintRecord(s);

		cout << endl<<left << setw(20) << "" << "_____________________________________________________________________________________\n";


	}

};

