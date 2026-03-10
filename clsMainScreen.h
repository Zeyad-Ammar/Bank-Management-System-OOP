#pragma once
#include<iostream>
#include<iomanip>
#include"clsScreenHeader.h"
#include"clsClientsListScreen.h"
#include"clsAddNewClient.h"
#include"clsDeleteClient.h"
#include"clsUpdateClient.h"
#include"clsFindClient.h"
#include"clsTransactionScreen.h"
#include"clsManageUsersScreen.h"
#include"clsLoginRegisterScreen.h"
#include "clsCurrencyExchangeScreen.h"

class clsMainScreen :protected clsScreenHeader
{

private:
	enum class enMainMenuOption
	{
		CLIENTSSCREEN=1,ADDNEWCLIENT,UPDATECLIENT,DELETECLIENT,FINDCLIENT,TRANSACTIONS,MANAGEUSERS,LOGINREGISTER,CURRENCYEXCHANGE,EXIT
	};

	static void _showClientsListScreen() {
		//0cout << "Clients List Screen will be here\n";
		clsClientsListScreen::printClientsList();
	}

	static void _showAddNewClientScreen() {
		//cout << " Add New Client Screen will be here\n";
		clsAddNewClient::addNewClient();
	}

	static void _showDeleteClientScreen() {
	//	cout << " Delete client screen  will be here\n";
		clsDeleteClient::deleteClient();
	
	}

	static void _showUpdateScreen() {
		//cout << " Update Client Screen will be here\n";
		clsUpdateClient::updateClient();
	}

	static void _showFindClientScreen() {
		//cout << "Find Client screen will be here\n";
		clsFindClient::findClient();
	}

	static void _showTransactionsScreen() {
		//	cout << "Transactions Screen will be here\n";

		clsTransactionScreen::transactionMenu();

	}

	static void _showManageUsersScreen() {
		//cout << "Manage users Screen will be here\n";
		clsManageUsersScreen::showManageUsersScreen();
	}

	static void _showCurrencyExchangeScreen() {
		//cout << "Currency Exchange Screen will be here\n";
		clsCurrencyExchangeScreen::showCurrencyExchangeScreen();
	}

	static void _showLogoutScreen() {
		//cout << "Logout Screen will be here\n";
		CurrentUser = clsBankUser::getEmptyUser();


	}

	static void _showLoginRegisterScreen() {
		clsLoginRegisterScreen::showLoginRegisterScreen();
	}

	static void _returnToMainMenu() {
		cout << "\t\t\t\t\tPress any key to back to the main menu\n";
		system("pause>0");
		showMainMenuScreen();
	}

	static short _readMainMenuOption() {
		cout <<left<<setw(37)<<""<< "Choose What do you want to do? [1 to 10]? ";
		short choose = clsInputValidate::readIntNumberBetween(1, 10);
		return choose;
	}



	static void _performMenuOptions(enMainMenuOption option) {
		switch (option)
		{
		case clsMainScreen::enMainMenuOption::CLIENTSSCREEN:
			system("cls");
			_showClientsListScreen();
			_returnToMainMenu();

			break;
		case clsMainScreen::enMainMenuOption::ADDNEWCLIENT:
			system("cls");
			_showAddNewClientScreen();
			_returnToMainMenu();
			break;
		case clsMainScreen::enMainMenuOption::UPDATECLIENT:
			system("cls");
			_showUpdateScreen();
			_returnToMainMenu();
			break;
		case clsMainScreen::enMainMenuOption::DELETECLIENT:
			system("cls");
			_showDeleteClientScreen();
			_returnToMainMenu();
			break;
		case clsMainScreen::enMainMenuOption::FINDCLIENT:
			system("cls");
			_showFindClientScreen();
			_returnToMainMenu();
			break;
		case clsMainScreen::enMainMenuOption::TRANSACTIONS:
			system("cls");
			_showTransactionsScreen();
			_returnToMainMenu();
			break;
		case clsMainScreen::enMainMenuOption::MANAGEUSERS:
			system("cls");
			_showManageUsersScreen();
			_returnToMainMenu();
			break;
		case clsMainScreen::enMainMenuOption::LOGINREGISTER:
			system("cls");
			_showLoginRegisterScreen();
			_returnToMainMenu();
			break;
		case clsMainScreen::enMainMenuOption::CURRENCYEXCHANGE:
			system("cls");
			_showCurrencyExchangeScreen();
			_returnToMainMenu();
			break;
		case clsMainScreen::enMainMenuOption::EXIT:
			system("cls");
			_showLogoutScreen();
			//system("pause>0");
			break;
		default:
			break;
		}
	}

public:

	static void showMainMenuScreen() {
		system("cls");
		clsMainScreen::showScreenHeader("Main Menu");
		cout << left;
		cout << setw(37) << "" << "========================================\n";
		cout << setw(37) << "" << "              Main Menu\n";
		cout << setw(37) << "" << "========================================\n";
		cout << setw(37) << "" << "[1] show Clients screen\n";
		cout << setw(37) << "" << "[2] Add New Client screen\n";
		cout << setw(37) << "" << "[3] Update Client screen\n";
		cout << setw(37) << "" << "[4] Delete Client screen\n";
		cout << setw(37) << "" << "[5] Find Client screen\n";
		cout << setw(37) << "" << "[6] Transactions\n";
		cout << setw(37) << "" << "[7] Manage Users\n";
		cout << setw(37) << "" << "[8] Show Login Register\n";
		cout << setw(37) << "" << "[9] Currency Exchange\n";
		cout << setw(37) << "" << "[10] Logout\n";
		cout << setw(37) << "" << "========================================\n";
		_performMenuOptions((enMainMenuOption)_readMainMenuOption());





	}



};

