#pragma once
#include<iostream>
#include<iomanip>
#include<cctype>
#include"clsScreenHeader.h"
#include"clsBankClient.h"


class clsUpdateClient:protected clsScreenHeader
{

private:
	static void _readClientInfo(clsBankClient& client) {

		cout << "\nEnter the First Name: ";
		client.FirstName = clsInputValidate::readString();
		cout << "\nEnter the Last Name: ";
		client.SecondName = clsInputValidate::readString();
		cout << "\nEnter the Email Name: ";
		client.Email = clsInputValidate::readString();
		cout << "\nEnter the Phone Number: ";
		client.Phone = clsInputValidate::readString();
		cout << "\nEnter the Pin Code: ";
		client.PinCode = clsInputValidate::readString();
		cout << "\nEnter the Balance: ";
		client.AccountBalance = clsInputValidate::readDblNumber();

	}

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
	static void updateClient() {
		if (!checkAccessRights(clsBankUser::UPDATECLIENT)) {
			return; //end the function excution
		}
		showScreenHeader("Update Client Screen");

	cout << "\nPlz enter the Account Number\n";
	string AccountNumber = clsInputValidate::readString();
	
	while (!clsBankClient::isClientExist(AccountNumber)) {
		cout << "Plz enter an exist Account Number\n";
		AccountNumber = clsInputValidate::readString();
	}

	clsBankClient client = clsBankClient::find(AccountNumber);

	_PrintClientCard(client);

	cout << "Are You sure to update this client? (y/n) ";
	char answer = 'n'; cin >> answer;
	if(tolower(answer)=='y')
	{
	cout << "\nUpdate Client";
	cout << "\n_____________________\n";
	_readClientInfo(client);

	clsBankClient::enSaveResults svResult = client.save();

	switch (svResult)
	{
	case clsBankClient::enSaveResults::svSucceeded:
		cout << "\nSaved Successfully :)\n";
		_PrintClientCard(client);
		break;
	case clsBankClient::enSaveResults::svFaildEmptyObject:
		cout << "\nError, can't save cuz Empty Mode :( \n";

		break;
	default:
		break;
	}
	}



}

};

