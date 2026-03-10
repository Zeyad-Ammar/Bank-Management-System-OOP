#pragma once
#include<iostream>
#include"MyClasses/clsDate.h"
#include"clsScreenHeader.h"
#include"MyClasses/clsInputValidate.h"
#include"clsCurrency.h"

class clsFindCurrencyScreen:clsScreenHeader
{
private:

	enum class enFindWay
	{
		CODE=1, COUNTRY = 2
	};

static	void _PrintCurrencyCard(clsCurrency currency) {
	cout << "\nCurrency Card\n";
	cout << "____________________________\n";
	cout << "Country  : " << currency.getCurrencyCountry() << endl;
	cout << "Code     : " << currency.getCurrencyAppriviation() << endl;
	cout << "name     : " << currency.getCurrencyName() << endl;
	cout << "Rate(1$) : " << currency.getCurrencyValue() << endl;
	cout << "____________________________\n";


	}

static void _findByCountry() {
	string countryName;
	cout << "\nEnter Country Name: "; cin >> countryName;

	clsCurrency currency = clsCurrency::findCurrencyByCountry(countryName);

	if (currency.isEmptyMode()) {
		cout << "\nThis Country Not Exist!\n";
	}
	else {
		cout << "\nCurrency Founded :)\n";
	}

	_PrintCurrencyCard(currency);
	
}


static void _findByCode() {
	string currencyCode;
	cout << "\nEnter Code Name: "; cin >> currencyCode;

	clsCurrency currency = clsCurrency::findCurrencyByApp(currencyCode);

	if (currency.isEmptyMode()) {
		cout << "\nThis Currency Code Not Exist!\n";
	}
	else {
		cout << "\nCurrency Founded :)\n";
		_PrintCurrencyCard(currency);
	}

	

}


public:

	static void showFindCurrencyScreen() {
		showScreenHeader("Find Currency Screen");

		cout << "Find By: [1] Code or [2] Country ? ";
		enFindWay choose = enFindWay(clsInputValidate::readIntNumberBetween(1, 2));

		switch (choose)
		{
		case clsFindCurrencyScreen::enFindWay::COUNTRY:
			_findByCountry();
			break;
		case clsFindCurrencyScreen::enFindWay::CODE:
			_findByCode();
			break;
		default:
			break;
		}

	}


};

