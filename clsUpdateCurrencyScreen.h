#pragma once
#include<iostream>
#include"clsScreenHeader.h"
#include"clsCurrency.h"
#include"MyClasses/clsInputValidate.h"


class clsUpdateCurrencyScreen:protected clsScreenHeader
{
private:
	static	void _PrintCurrencyCard(clsCurrency currency) {
		cout << "\nCurrency Card\n";
		cout << "____________________________\n";
		cout << "Country  : " << currency.getCurrencyCountry() << endl;
		cout << "Code     : " << currency.getCurrencyAppriviation() << endl;
		cout << "name     : " << currency.getCurrencyName() << endl;
		cout << "Rate(1$) : " << currency.getCurrencyValue() << endl;
		cout << "____________________________\n";


	}

	static double _readTheNewRate()
	{
		cout << "Update Currency Rate\n";
		cout << "_______________________\n";
		cout << "Enter New Rate: ";
		double rate = clsInputValidate::readDblNumberBetween(0,1e9);

		return rate;

	}

public:

	static void showUpdateCurrencyScreen() {
		showScreenHeader("Update Currency Screen");

		cout << "\nPlz Enter the Currency Code: ";
		string currencyCode; cin >> currencyCode;

		

		while (!clsCurrency::isExist(currencyCode)) {
			cout << "Currency Not Founded, Enter another code: ";
			cin >> currencyCode;
		}
		
		clsCurrency currency = clsCurrency::findCurrencyByApp(currencyCode);
			_PrintCurrencyCard(currency);
			cout << "Are you sure to update this currency Rate? (y/n) :";
			char answer = 'n'; cin >> answer;
			if (tolower(answer) == 'y') {

				double nRate=_readTheNewRate();
				
				if(currency.updateCurrencyValue(nRate)){

				cout << "\nCurrency Rate Updated Successfully :)\n";

				_PrintCurrencyCard(currency);
				}


			}


		

	}


};

