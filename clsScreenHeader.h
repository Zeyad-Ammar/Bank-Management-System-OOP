#pragma once
#include<string>
#include<iostream>
#include<iomanip>
#include"clsBankUser.h"
#include"Global.h"
#include"MyClasses/clsDate.h"


using namespace std;

class clsScreenHeader
{
protected:
	

    static void	showScreenHeader(string title, string subTitle="") {
	
	cout << left << setw(37) << "" << "____________________________________________\n";
	 cout << left << setw(51) << "" << title << endl;
	 if(subTitle!="")
	 	cout << left << setw(50) << "" << subTitle << endl;
	 cout << left << setw(37) << "" << "____________________________________________\n";

	 cout<<endl << left << setw(37) << "" << "User: " << CurrentUser.userName << endl;
	 cout << left << setw(37) << "" << "Date: " << clsDate::dateToString(clsDate::getSystemDate()) <<endl<< endl;

	}

	static bool checkAccessRights(clsBankUser::enUserPermissions Permission) {
		
		if (!CurrentUser.checkAccessPermission(Permission)) {//not have the permission
			
			cout << left << setw(37) << "" << "___________________________________________________\n";
			cout << left << setw(37)<<"" << "\t\tAccess Denied, Contact Your Admin!\n";
				cout << left << setw(37) << "" << "___________________________________________________\n";

			return 0;

		}
		return 1;
	}

};

