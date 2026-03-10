#pragma once
#include"clsScreenHeader.h"
#include"MyClasses/clsInputValidate.h"
#include<iostream>
#include<iomanip>
#include<cctype>
#include"clsBankClient.h"
#include"MyClasses/clsUtili.h"

using namespace std;


class clsDepositScreen :protected clsScreenHeader
{
private:
	static void _PrintClientCard(clsBankClient client) {
		cout << "\nClient Card";
		cout << "\n____________________________";
		cout << "\nFirstName : " << client.FirstName;
		cout << "\nSecondName : " << client.SecondName;
		cout << "\nFullName : " << client.fullName();
		cout << "\nEmail : " << client.Email;
		cout << "\nPhone : " << client.Phone;
		cout << "\nA.N : " << client.getAccountNumber();
		cout << "\nPassword : " << client.PinCode;
		cout << "\nBalance : " << client.AccountBalance;
		cout << "\n____________________________\n";


	}
	static double _readDepositAmount() {
		cout << "Enter the amount U want to Deposit:\n \'Max Amount is 2 Billion\' ";
		return clsInputValidate::readDblNumberBetween(1, 2e9);
	}

public:

	static void showDepositScreen() {

		showScreenHeader("Deposit Screen");

		cout << "Enter the Account Number: ";
		string AccountNumber = clsInputValidate::readString();

		while (!clsBankClient::isClientExist(AccountNumber)) {
			cout << "the Account Number [" << AccountNumber << "] not found. Enter another one: ";
			AccountNumber = clsInputValidate::readString();


		}


		clsBankClient client = clsBankClient::find(AccountNumber);

		_PrintClientCard(client);

		double depositAmount = _readDepositAmount();

		cout << "Are U sure To Make This Process? ";
		char choose = 'n';
		cin >> choose;

		if (tolower(choose) == 'y') {
			if (client.makeDeposit(depositAmount)) {
				cout << "The Deposit Operation Done Successfully :)\n";
				cout << "The new Balance is " << client.AccountBalance << endl;
				cout << "( " << clsUtili::NumberToText(client.AccountBalance) <<" )" << endl;
			}
			else {
				cout << "Error :(\n";
			}
		}
		else {

			cout << "The operation is Canceled\n";

		}


	}
};

