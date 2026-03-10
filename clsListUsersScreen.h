#pragma once
#include<iostream>
#include<iomanip>
#include"MyClasses/clsInputValidate.h"
#include"clsScreenHeader.h"
using namespace std;

class clsListUsersScreen:protected clsScreenHeader
{
private:

	static void _printUserLine(clsBankUser user) {
		cout<<left << setw(3) << "" << '|' << setw(15) << user.userName <<
			'|' << setw(10) << user.password <<
			'|' << setw(15) << user.FirstName <<
			'|' << setw(15) << user.SecondName <<
			'|' << setw(25) << user.Email <<
			'|' << setw(15) << user.Phone <<
			'|' << setw(5) << user.permission << '\n';
	}
public:

	static void showListUsersScreen() {
		vector<clsBankUser> vUsers = clsBankUser::getUsersList();

		showScreenHeader("Users List Screen","   ("+ to_string(vUsers.size()) + ") " + "Users(s).");
		//header
		cout << endl << setw(3) << "" << "___________________________________________________________________________________________________________________\n";
		cout << setw(3) << "" << '|' << setw(15) << " User Name " <<
			'|' << setw(10) << " Password " <<
			'|' << setw(15) << " First Name " <<
			'|' << setw(15) << " Last Name " <<
			'|' << setw(25) << "  Email " <<
			'|' << setw(15) << "  Phone " <<
			'|' << setw(5) << " Permission  " ;
		cout << endl << setw(3) << "" << "___________________________________________________________________________________________________________________\n";


		if (vUsers.size() == 0)
			cout <<endl<<clsUtili::taps(7)<< "No Users available :(\n";
		else
			for (clsBankUser &user: vUsers) {
				_printUserLine(user);
			}

		cout << setw(3) << "" << "___________________________________________________________________________________________________________________\n";


	}


};

