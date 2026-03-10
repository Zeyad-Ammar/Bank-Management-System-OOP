#pragma once
#include<iostream>
#include<iomanip>
#include<cctype>
#include"clsScreenHeader.h"
#include"clsBankClient.h"


using namespace std;



class clsTotalBalances:protected clsScreenHeader
{
private:
static	void _printClientBalance(clsBankClient& client) {
		cout << setw(17) << "" << "|" << left << setw(20) << client.getAccountNumber()
			<< "|" << setw(40) << client.fullName()
			<< "|" << setw(10) << client.AccountBalance << '\n';
	}

public:
	
   static	void printTotalBalances() {
		vector<clsBankClient> vClients = clsBankClient::getClientsList();
		clsScreenHeader::showScreenHeader("Total Balances", " (" + to_string(vClients.size()) + ") Client(s).");
		//cout << clsUtili::taps(3) << \n";
		cout << setw(17) << "" << "_____________________________________________________________________________\n";
		cout << setw(17) << "" << "|" << left << setw(20) << "Account Number "
			<< "|" << setw(40) << "Client Name "
			<< "|" << setw(10) << "Balance ";
		cout <<endl << setw(17) << "" << "_____________________________________________________________________________\n";


		if (vClients.size() == 0)
			cout << clsUtili::taps(4) << "<<<No Clients>>>\n";
		else
			for (clsBankClient& c : vClients)
				_printClientBalance(c);

		cout <<endl << setw(17) << "" << "_____________________________________________________________________________\n";
		double totalBalances = clsBankClient::getTotalBalance();
		cout << clsUtili::taps(6) << "Total Balances = " << totalBalances << '\n';
		cout << clsUtili::taps(6) << "( " << clsUtili::NumberToText((int)totalBalances) << " )" << '\n';


	}



};

