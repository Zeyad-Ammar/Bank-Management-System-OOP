#pragma once
#include<iostream>
#include<iomanip>
#include<cctype>
#include"clsScreenHeader.h"
#include"clsBankClient.h"
#include"MyClasses/clsInputValidate.h"
#include"MyClasses/clsUtili.h"


using namespace std;


class clsWithdrawScreen:protected clsScreenHeader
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

public:

	static void showWithdrawScreen() {
		showScreenHeader("Withdraw Screen");

		cout << "Enter the Account Number: ";
		string AccountNumber = clsInputValidate::readString();

		while (!clsBankClient::isClientExist(AccountNumber)) {
			cout << "the Account Number [" << AccountNumber << "] not found. Enter another one: ";
			AccountNumber = clsInputValidate::readString();
		}

		clsBankClient client = clsBankClient::find(AccountNumber);

		_PrintClientCard(client);

		cout << "Enter the Withdraw Amount: form [ 1 to " << client.AccountBalance << " ] : ";
		double withdrawAmount = clsInputValidate::readDblNumberBetween(1, client.AccountBalance);

		cout << "Are U sure to Make the Withdraw Operation? ";
		char choose = 'n'; cin >> choose;

		if (tolower(choose) == 'y') {
			if (client.makeWithdraw(withdrawAmount)) {
				cout << "The Withdraw Operation Done Successfully :)\n";
				cout << "The new Balance is " << client.AccountBalance << endl;
				cout << "( " << clsUtili::NumberToText(client.AccountBalance) << " )" << endl;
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

