#pragma once
#include<iostream>
#include"clsScreenHeader.h"
#include"clsCurrency.h"
#include"MyClasses/clsInputValidate.h"
using namespace std;

class clsCurrencyCalculatorScreen:protected clsScreenHeader
{
private:

	static clsCurrency _readCurrencyCode() {
		cout << "Plz Enter Currency code: ";
		string code; cin >> code;

		while (!clsCurrency::isExist(code)) {
			cout << "Not Exist, Enter another Code: ";
			cin >> code;

		}

		return clsCurrency::findCurrencyByApp(code);


	}

	
	static void _convertFromCard(clsCurrency currency) {
		cout << "\nConvert From\n";
		cout << "____________________________\n";
		cout << "Country  : " << currency.getCurrencyCountry() << endl;
		cout << "Code     : " << currency.getCurrencyAppriviation() << endl;
		cout << "name     : " << currency.getCurrencyName() << endl;
		cout << "Rate(1$) : " << currency.getCurrencyValue() << endl;
		cout << "____________________________\n";

	}

	static void _convertToCard(clsCurrency currency) {
		cout << "\nConvert From USD To\n";
		cout << "____________________________\n";
		cout << "Country  : " << currency.getCurrencyCountry() << endl;
		cout << "Code     : " << currency.getCurrencyAppriviation() << endl;
		cout << "name     : " << currency.getCurrencyName() << endl;
		cout << "Rate(1$) : " << currency.getCurrencyValue() << endl;
		cout << "____________________________\n";

	}

public:


	static void showCurrencyCalculatorScreen() {
		char answer = 'y';
		while(tolower(answer)=='y'){
		system("cls");
		showScreenHeader("Currency Calculator Screen");


		cout << "\nEnter the Currency Code, You want to convert From:\n";
		clsCurrency c1 = _readCurrencyCode();


		cout << "\nEnter the Currency Code, You want to convert To:\n";
		clsCurrency c2 = _readCurrencyCode();

		cout << "\nEnter the Amount U want to Exchange: ";
		double amount = clsInputValidate::readDblNumberBetween(0, 2e9);

		if(c1.getCurrencyAppriviation()!="USD"){
		_convertFromCard(c1);

		cout <<endl<< amount <<" "<< c1.getCurrencyAppriviation() << " = " << c1.convertToDollar(amount) << " USD\n";
		}

		if(c2.getCurrencyAppriviation()!="USD"){
		_convertToCard(c2);

		cout<<endl << amount << " "<<c1.getCurrencyAppriviation() << " = " << c2.convertFromDollar(c1.convertToDollar(amount)) << " "<<c2.getCurrencyAppriviation() << endl;
		}


		cout << "\nDo you want to perform another calculation? y/n: ";
		cin >> answer;
		}

		
		
	}


};

