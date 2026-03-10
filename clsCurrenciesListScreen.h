#pragma once
#include<iostream>
#include"clsCurrency.h"
#include"clsScreenHeader.h"
class clsCurrenciesListScreen:protected clsScreenHeader
{
private:
	static void _printCurrencyLine(clsCurrency& currency) {
		cout << setw(5) << "" << "|" << left << setw(30) << currency.getCurrencyCountry()
			<< "|" << setw(10) << currency.getCurrencyAppriviation()
			<< "|" << setw(40) << currency.getCurrencyName()
			<< "|" << setw(10) << currency.getCurrencyValue() << endl;
	}

public:

	static void showCurrenciesListScreen() {
		vector<clsCurrency> vCurrenciesList = clsCurrency::getCurrenciesList();
			showScreenHeader("Currencies List Screen", "("+to_string(vCurrenciesList.size())+") Record(s)");

			//table header
			cout << left << setw(5) << "" << "_________________________________________________________________________________________________________________\n";
			cout << setw(5) << "" << "|" << left << setw(30) << "Country "
				<< "|" << setw(10) << "Code "
				<< "|" << setw(40) << "Name "
				<< "|" << setw(10) << "Rate/(1$) "<<endl;
			cout << left << setw(5) << "" << "_________________________________________________________________________________________________________________\n";
	
			if (vCurrenciesList.size() == 0) {
				cout << "\n\n\t\t\t\t\t\tNo Currencies Available :(\n\n";
			}
			else {
				for (clsCurrency c : vCurrenciesList) {
					_printCurrencyLine(c);
				}
			}
			cout << left << setw(5) << "" << "_________________________________________________________________________________________________________________\n";

	
	}

};

