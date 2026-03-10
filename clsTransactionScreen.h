#pragma once
#include<iostream>
#include<iomanip>
#include"clsBankClient.h"
#include"clsScreenHeader.h"
#include"MyClasses/clsInputValidate.h"
#include"clsDepositScreen.h"
#include"clsWithdrawScreen.h"
#include"clsTotalBalances.h"
#include"clsTransferScreen.h"
#include"clsTransferRegisterScreen.h"
using namespace std;

class clsTransactionScreen:protected clsScreenHeader
{
private:

	enum class enTransactionMenuOption
	{
		DEPOSIT=1,WITHDRAW,TOTALBALANCES,TRANSFER,TRANSFERREGISTER,MAINMENU
	};

	static 	void _depositScreen() {
		clsDepositScreen::showDepositScreen();
	}
	
	static void _withdrawScreen() {
		//cout << "Withdraw screen will be here\n";
		clsWithdrawScreen::showWithdrawScreen();

	}

	static void _totalBalancesScreen() {
		//cout << "Total Balances screen will be here\n";
		clsTotalBalances::printTotalBalances();
	}

	static void _showTransferScreen() {
		clsTransferScreen::showTransferScreen();
	}

	static void _backToTransactionMenu() {
		cout << "Press any Key to back to Transaction Menu.";
		system("pause>0");
		transactionMenu();
	}

	static void _showTransferRegisterScreen() {
		clsTransferRegisterScreen::showTransferRegisterScreen();
	}

static	void _performTransactionOptions(enTransactionMenuOption option) {

		switch (option)
		{
		case clsTransactionScreen::enTransactionMenuOption::DEPOSIT:
			system("cls");
			_depositScreen();
			_backToTransactionMenu();
			break;
		case clsTransactionScreen::enTransactionMenuOption::WITHDRAW:
			system("cls");
			_withdrawScreen();
			_backToTransactionMenu();
			break;
		case clsTransactionScreen::enTransactionMenuOption::TOTALBALANCES:
			system("cls");
			_totalBalancesScreen();
			_backToTransactionMenu();
			break;
		case clsTransactionScreen::enTransactionMenuOption::TRANSFER:
			system("cls");
			_showTransferScreen();
			_backToTransactionMenu();
			break;
		case clsTransactionScreen::enTransactionMenuOption::TRANSFERREGISTER:
			system("cls");
			_showTransferRegisterScreen();
			_backToTransactionMenu();
			break;
		case clsTransactionScreen::enTransactionMenuOption::MAINMENU:
			//will back cuz the call of this function will end
			break;
		default:
			break;
		}

	}

static int _readTransactionOption() {
	cout << setw(37) << "" << "Plz enter ur Choice: ";
		int option = clsInputValidate::readIntNumberBetween(1, 6);

		return option;
	}
	
public:


	static void transactionMenu(){


	system("cls");
	
	if (!checkAccessRights(clsBankUser::TRANSACTIONS)) {
		return; //end the function excution
	}
	
	showScreenHeader("Transaction Screen");
	
	cout << left;
	cout << setw(37) << "" << "========================================\n";
	cout << setw(37) << "" << "              Transaction Menu\n";
	cout << setw(37) << "" << "========================================\n";
	cout << setw(37) << "" << "[1] Deposit\n";
	cout << setw(37) << "" << "[2] Withdraw\n";
	cout << setw(37) << "" << "[3] Total Balances\n";
	cout << setw(37) << "" << "[4] Make Transfer\n";
	cout << setw(37) << "" << "[5] Transfer Register\n";
	cout << setw(37) << "" << "[6] Main Menu\n";
	cout << setw(37) << "" << "========================================\n";
	_performTransactionOptions((enTransactionMenuOption)_readTransactionOption() );

	}
};

