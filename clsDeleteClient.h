#pragma once
#include<iostream>
#include<iomanip>
#include"clsBankClient.h"
#include"clsScreenHeader.h"

class clsDeleteClient:protected clsScreenHeader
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

static	void deleteClient() {
	
	if (!checkAccessRights(clsBankUser::DELETECLIENT)) {
		return; //end the function excution
	}
	clsScreenHeader::showScreenHeader("Delete Client Screen");

	cout << "\nEnter the Account Number U want to Delete it:\n";
	string AccountNumber = clsInputValidate::readString();
	while (!clsBankClient::isClientExist(AccountNumber)) {
		cout << "Plz enter an exist Account Number:\n";
		AccountNumber = clsInputValidate::readString();
	}

	clsBankClient client = clsBankClient::find(AccountNumber);
	_PrintClientCard(client);

	cout << "\nAre you Sure to Delete (y/n) ?\n";
	char answer = 'n';
	cin >> answer;

	if (tolower(answer) == 'y') {
		if (client.deleteClient()) {
			cout << "\nDeleted Successfully :) \n";
			_PrintClientCard(client);
		}
	}

}

};

