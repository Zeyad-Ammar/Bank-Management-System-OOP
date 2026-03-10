#pragma once
#include<iostream>
#include<fstream>
#include<vector>
#include<string>
#include"MyClasses/clsString.h"
using namespace std;


class clsCurrency
{
private:
	enum class enMode
	{
		EmptyMode = 0, UpdateMode = 1
	};

	enMode _mode;
	string _CurrencyCountry;
	string _CurrencyAppriviation;
	string _CurrencyName;
	double _CurrencyValueByDollar;//the only value can updated

	static string _convertObjectToLine(clsCurrency currency) {
		string line;
		string delim = "#//#";
		line += currency._CurrencyCountry + delim;
		line += currency._CurrencyAppriviation + delim;
		line += currency._CurrencyName + delim;
		line += to_string(currency._CurrencyValueByDollar);
		return line;
	}

	static clsCurrency _getEmptyObject() {
		return clsCurrency(enMode::EmptyMode, "", "", "", 0);
	}

	static clsCurrency _convertLineToObject(string line) {
		vector<string> objectData = clsString::split(line, "#//#");
		

		return clsCurrency(enMode::UpdateMode, objectData[0], objectData[1], objectData[2], stod(objectData[3]));


	}

	static vector<clsCurrency> _loadAllCurrencyRecords() {
		vector<clsCurrency> vCurrencyList;
		fstream myFile;
		myFile.open("currency.txt", ios::in);
		if (myFile.is_open()) {
			string line;
			while (getline(myFile, line)) {
				vCurrencyList.push_back(_convertLineToObject(line));
			}
		}
		return vCurrencyList;
	}

	void _updateDataInTheFile() {
		fstream myFile;
		vector<clsCurrency> currencyList=_loadAllCurrencyRecords();
		myFile.open("currency.txt", ios::out);
		if (myFile.is_open()) {
		
			for (clsCurrency c : currencyList) {
				if (clsString::upperAllString(c._CurrencyAppriviation) == clsString::upperAllString(this->_CurrencyAppriviation))
				{
					myFile << _convertObjectToLine(*this)<<endl;
				}
				else {
					myFile << _convertObjectToLine(c)<<endl;
				}
			}


		}

	}

public:


	clsCurrency(enMode mode,string country,string appriviation,string currencyName,double value) {
		_mode = mode;
		_CurrencyCountry = country;
		_CurrencyAppriviation = appriviation;
		_CurrencyName = currencyName;
		_CurrencyValueByDollar = value;
	}

	bool isEmptyMode()
	{
		return (_mode == enMode::EmptyMode) ;
	}

	static bool isExist(string code) {
		return (findCurrencyByApp(code)._mode != enMode::EmptyMode);
	}

	string getCurrencyCountry() {
		return _CurrencyCountry;
	}

	string getCurrencyAppriviation() {
		return _CurrencyAppriviation;
	}

	string getCurrencyName() {
		return _CurrencyName;
	}

	double getCurrencyValue() {
		return _CurrencyValueByDollar;
	}

	bool updateCurrencyValue(double newValue) {
		_CurrencyValueByDollar = newValue;
		//save it in the file
		_updateDataInTheFile();

		return 1;
	}

	static clsCurrency findCurrencyByApp(string currencyApp) {

		fstream myFile;

		myFile.open("currency.txt", ios::in);

		if (myFile.is_open()) {
			string line;
			while (getline(myFile, line)) {
				clsCurrency c = _convertLineToObject(line);
				if (clsString::upperAllString(c._CurrencyAppriviation) == clsString::upperAllString(currencyApp)) {
					myFile.close();
					return c;
				}
			}

		}
		myFile.close();
		return _getEmptyObject();
		//this code more efficant than load all currency list then search about the
		//currency cuz if my currency is the first it will load it only then stop
		//but if we load all lines in vector first this will take more time
		//cuz it will load all lines and convert them to objects first
	}

	static clsCurrency findCurrencyByCountry(string currencyCountry) {

		fstream myFile;

		myFile.open("currency.txt", ios::in);

		if (myFile.is_open()) {
			string line;
			while (getline(myFile, line)) {
				clsCurrency c = _convertLineToObject(line);
				if (clsString::upperAllString(c._CurrencyCountry) == clsString::upperAllString(currencyCountry)) {
					myFile.close();
					return c;
				}
			}

		}
		myFile.close();
		return _getEmptyObject();

	}

	static vector<clsCurrency> getCurrenciesList() {
		return _loadAllCurrencyRecords();
	}

	 double convertToDollar(double value) {

		return value / _CurrencyValueByDollar;

	}

	 double convertFromDollar( double valueByDollars) {

		return valueByDollars * _CurrencyValueByDollar;

	}

};

