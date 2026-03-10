#pragma once
#include<iostream>
#include<iomanip>
#include<string>
#include"clsScreenHeader.h"
#include"clsBankClient.h"

class clsClientsListScreen:protected clsScreenHeader
{

private:
    static void _printClientLine(clsBankClient& client) {
		cout << setw(5) << "" << "|" << left << setw(15) << client.getAccountNumber()
			<< "|" << setw(25) << client.fullName()
			<< "|" << setw(15) << client.Phone
			<< "|" << setw(30) << client.Email
			<< "|" << setw(10) << client.PinCode
			<< "|" << setw(10) << client.AccountBalance << '\n';
	}
	

public:
	static void printClientsList() {

		
		if (!checkAccessRights(clsBankUser::CLIENTLIST)) {
			return; //end the function excution
		}
		vector<clsBankClient> vClients = clsBankClient::getClientsList();

		clsScreenHeader::showScreenHeader("Clients List", " " + to_string( vClients.size())+" "+"Client(s).");
		
		cout <<left<< setw(5)<<""<<"_________________________________________________________________________________________________________________\n";
		cout  << setw(5)<<""<< "|" << left << setw(15) << "Account Number "
			<< "|" << setw(25) << "Client Name "
			<< "|" << setw(15) << "Phone "
			<< "|" << setw(30) << "Email "
			<< "|" << setw(10) << "Pin Code "
			<< "|" << setw(10) << "Balance ";
		cout <<endl<< setw(5) << "" << "_________________________________________________________________________________________________________________\n";


		if (vClients.size() == 0)
			cout << clsUtili::taps(6) << "<<<No Clients>>>\n";
		else
			for (clsBankClient& c : vClients)
				_printClientLine(c);

		cout <<endl<< setw(5) << "" << "_________________________________________________________________________________________________________________\n";


	}

};

