#pragma once
#include"clsScreenHeader.h"
#include"clsBankClient.h"
#include"MyClasses/clsInputValidate.h"



class clsTransferScreen: protected clsScreenHeader
{
private:

	static void _PrintClientCard(clsBankClient client) {
		cout << "\nClient Card";
		cout << "\n____________________________";
		cout << "\nFullName : " << client.fullName();
		cout << "\nA.N : " << client.getAccountNumber();
		cout << "\nBalance : " << client.AccountBalance;
		cout << "\n____________________________\n";


	}

	static clsBankClient _readAccountTransferFrom() {
		bool readFailed = 0;
		string Ac;
		clsBankClient client1 = clsBankClient::find("");
		cout << "Enter the Account Number to make transfer from: ";
		do {
			if (readFailed) {
				cout << "The Account Number not Exist, Enter another one: ";
			}

			cin >> Ac;
			client1 = clsBankClient::find(Ac);
			readFailed = client1.isEmptyMode();
		} while (readFailed);

		return client1;
	}

	static clsBankClient _readAccountTransferTo() {
		bool readFailed = 0;
		string Ac;
		clsBankClient client1 = clsBankClient::find("");
		cout << "Enter the Account Number to make transfer To: ";
		do {
			if (readFailed) {
				cout << "The Account Number not Exist, Enter another one: ";
			}

			cin >> Ac;
			client1 = clsBankClient::find(Ac);
			readFailed = client1.isEmptyMode();
		} while (readFailed);

		return client1;
	}

	static double _readTransferAmount(clsBankClient sourceAccount) {
		double amount;
		cout << "\nEnter Transfer Amount? ";

		amount = clsInputValidate::readDblNumberBetween(1, 1e9);

		while (amount > sourceAccount.AccountBalance)
		{
			cout << "\nAmount Exceeds the available Balance, Enter another Amount ? ";
			amount = clsInputValidate::readDblNumberBetween(1, 1e9,"The Available Range between [1,10^9]");
		}
		return amount;

	}

public:

	static void showTransferScreen() {

		showScreenHeader("Transfer Screen");

		clsBankClient client1 = _readAccountTransferFrom();
		clsBankClient client2 = clsBankClient::find("");
		_PrintClientCard(client1);
		bool failed = 0;
		//to prevent make transfer between the same account
		do {
			if (failed) {
				cout << "Can't Make transfer between the same Account, Enter another Account Number: ";
			}
			 client2 = _readAccountTransferTo();

			 failed = 1;
		} while (client1.getAccountNumber() == client2.getAccountNumber());
		

		_PrintClientCard(client2);

		
		double transferAmount = _readTransferAmount(client1);

		cout << "Are You sure to make this transaction: ";
		char answer = 'n';
		cin >> answer;
		if('y' == tolower(answer)){

		if (client1.transfer(transferAmount,client2)) {//withdraw process failed 
			cout << "\nTransfer Done Successfully :)\n";
			
		}
		else {
			cout << "Transfer Failed\n";
		}
		_PrintClientCard(client1);
		_PrintClientCard(client2);
		
		}



	}

};

