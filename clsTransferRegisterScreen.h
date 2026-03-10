#pragma once
#include"clsBankClient.h"
#include<iostream>
#include"clsScreenHeader.h"


class clsTransferRegisterScreen:protected clsScreenHeader
{
private:

	static void _printRecordLine(clsBankClient::stTransferRecord record) {
		cout << setw(5) << "" << "| " << setw(25) << record.dateTime
			<< "| " << setw(10) << record.sourceAccountNumber
			<< "| " << setw(10) << record.destinationAccountNumber
			<< "| " << setw(10) << record.transferAmount
			<< "| " << setw(15) << record.sourceBalance
			<< "| " << setw(15) << record.destinationBalance
			<< "| " << setw(10) << record.userUserName << endl;
	}

	static void showTransactionTableHeader() {
		cout << left << setw(5) << "" << "_________________________________________________________________________________________________________\n";
		cout << setw(5) << ""<< "| " << setw(25) << "Date/Time"
			<< "| " << setw(10) << "s.Acct"
			<< "| " << setw(10) << "d.Acct"
			<< "| " << setw(10) << "Amount"
			<< "| " << setw(15) << "s.Balance"
			<< "| " << setw(15) << "d.Balance"
			<< "| " << setw(10) << "User" << endl;
		cout << left << setw(5) << "" << "_________________________________________________________________________________________________________\n";






	
	}

public:

	static void showTransferRegisterScreen() {

		vector<clsBankClient::stTransferRecord> transferRecords = clsBankClient::getTransferFileRecords();
		showScreenHeader("Transfer Log List Screen", "(" + to_string(transferRecords.size()) + ") Record(s).");

		showTransactionTableHeader();
		
		if (transferRecords.size() == 0) {
			cout << "\nNo Transfer Operations Available.\n";
		}else{
		for (clsBankClient::stTransferRecord record : transferRecords) {
			_printRecordLine(record);
		}
		}
		cout << left << setw(5) << "" << "_________________________________________________________________________________________________________\n";


	}

};

