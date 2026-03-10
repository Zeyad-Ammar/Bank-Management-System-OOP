#pragma once
#include<iostream>
#include<iomanip>
#include"clsScreenHeader.h"
#include"clsBankClient.h"

class clsAddNewClient:protected clsScreenHeader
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

	static void addNewClient() {

		if (!checkAccessRights(clsBankUser::ADDNEWCLIENT)) {
			return; //end the function excution
		}

		showScreenHeader("Add New Client Screen");

		cout << "\nEnter the Account Number U want:\n";
		string AccountNumber = clsInputValidate::readString();

		while (clsBankClient::isClientExist(AccountNumber)) {
			cout << "this Account Number Exist Enter another one\n";
			AccountNumber = clsInputValidate::readString();


		}

		clsBankClient client = clsBankClient::NewClient(AccountNumber);

		cout << "\nNew Client\n";
		cout << "_____________________\n";
		_readClientInfo(client);

		clsBankClient::enSaveResults svResult = client.save();

		switch (svResult)
		{
		case clsBankClient::svFaildEmptyObject:
			cout << "\nError Empty Object :(\n";
			break;
		case clsBankClient::svSucceeded:
			cout << "\nSaved succeeded :)\n";
			_PrintClientCard(client);

			break;
		case clsBankClient::svFaildExistObject:
			cout << "\nError Exist Object :(\n";

			break;
		default:
			break;
		}

	}

};

