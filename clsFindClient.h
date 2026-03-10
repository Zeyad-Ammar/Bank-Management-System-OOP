#pragma once
#include<iostream>
#include<iomanip>
#include"clsScreenHeader.h"
#include"clsBankClient.h"

class clsFindClient:protected clsScreenHeader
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

	static void findClient() {

		if (!checkAccessRights(clsBankUser::FINDCLIENT)) {
			return; //end the function excution
		}
		showScreenHeader("Find Client Screen");

		cout << "\nPlz enter the Account Number\n";
		string AccountNumber = clsInputValidate::readString();

		while (!clsBankClient::isClientExist(AccountNumber)) {
			cout << "Plz enter an exist Account Number\n";
			AccountNumber = clsInputValidate::readString();
		}

		clsBankClient client = clsBankClient::find(AccountNumber);

		if (!client.isEmptyMode()) {
			cout << "Founded :)\n";
			_PrintClientCard(client);
		}
		else {
			cout << "Not Founded :(\n";

		}


	}

};

