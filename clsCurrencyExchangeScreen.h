#pragma once
#include<iostream>
#include"clsScreenHeader.h"
#include"MyClasses/clsInputValidate.h"
#include"clsCurrenciesListScreen.h"
#include"clsFindCurrencyScreen.h"
#include"clsUpdateCurrencyScreen.h"
#include"clsCurrencyCalculatorScreen.h"
using namespace std;


class clsCurrencyExchangeScreen:protected clsScreenHeader
{
private:

	enum class enCurrencyExchangeOption
	{
		LISTCURRENCIES=1,FINDCURRENCY,UPDATERATE,CURRENCYCALCULATOR,MAINMENU
	};

	static enCurrencyExchangeOption _readMenuOption() {
		cout <<left << setw(37) << "" << "Choose what do you want to do? [1,5]: ";
		short choose = clsInputValidate::readIntNumberBetween(1, 5);
		return enCurrencyExchangeOption(choose);
	}

	static void _backToCurrencyExchangeMenu() {
		cout << left << setw(37) << "" << "Enter any key to back to Currency Exchange Screen";
		system("pause>0");
		showCurrencyExchangeScreen();
	}

	static void _showListCurrenciesScreen() {
		//cout << "list" << endl;
		clsCurrenciesListScreen::showCurrenciesListScreen();
	}

	static void _showFindCurrencyScreen() {
		//cout << "Find" << endl;
		clsFindCurrencyScreen::showFindCurrencyScreen();
	}

	static void _showUpdateRateCurrencyScreen() {
		//cout << "Update" << endl;

		clsUpdateCurrencyScreen::showUpdateCurrencyScreen();

	}

	static void _showCurrencyCalculatorScreen() {
		//cout << "calculator" << endl;
		clsCurrencyCalculatorScreen::showCurrencyCalculatorScreen();
	}

	static void _performMenuOptions(enCurrencyExchangeOption option) {

		switch (option)
		{
		case clsCurrencyExchangeScreen::enCurrencyExchangeOption::LISTCURRENCIES:
			system("cls");
			_showListCurrenciesScreen();
			_backToCurrencyExchangeMenu();

			break;
		case clsCurrencyExchangeScreen::enCurrencyExchangeOption::FINDCURRENCY:
			system("cls");
			_showFindCurrencyScreen();
			_backToCurrencyExchangeMenu();
			break;
		case clsCurrencyExchangeScreen::enCurrencyExchangeOption::UPDATERATE:
			system("cls");
			_showUpdateRateCurrencyScreen();
			_backToCurrencyExchangeMenu();
			break;
		case clsCurrencyExchangeScreen::enCurrencyExchangeOption::CURRENCYCALCULATOR:
			system("cls");
			_showCurrencyCalculatorScreen();
			_backToCurrencyExchangeMenu();
			break;
		case clsCurrencyExchangeScreen::enCurrencyExchangeOption::MAINMENU:
			//no thing to do it will back as it self cuz it will pop form the stack
			break;
		default:
			break;
		}

	}

public:

	static void showCurrencyExchangeScreen() {
		system("cls");
		showScreenHeader("Currency Exchange Main Screen");

		cout << left;
		cout << setw(37) << "" << "========================================\n";
		cout << setw(37) << "" << "              Currency Exchange Menu\n";
		cout << setw(37) << "" << "========================================\n";
		cout << setw(37) << "" << "[1] List Currencies\n";
		cout << setw(37) << "" << "[2] Find Currency\n";
		cout << setw(37) << "" << "[3] Update Rate\n";
		cout << setw(37) << "" << "[4] Currency Calculator\n";
		cout << setw(37) << "" << "[5] Main Menu\n";
		cout << setw(37) << "" << "========================================\n";
		_performMenuOptions((enCurrencyExchangeOption)_readMenuOption());
	}

};

