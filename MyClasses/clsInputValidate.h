#pragma once
#include<iostream>
using namespace std;

#include"clsDate.h"
#include"clsString.h"
#include"clsUtili.h"

class clsInputValidate
{
public:
	template<typename x> static bool isNumberBetween(x num, x from, x to) {
		if (from > to)
			swap(from, to);
		x dif1 = num - from;
		x dif2 = to - num;

		if ((!dif1) || (!dif2) || dif1 >= 1e-5 && dif2 >= 1e-5) {
			return 1;
		}

		return 0;
	}

	static bool isDateBetween(clsDate date, clsDate from, clsDate to) {

		if (clsDate::isDate1AfterDate2(from, to)) {
			clsDate::swapDates(from, to);
		}

		return (clsDate::isDate1AfterDate2(date, from) || clsDate::isDate1EqualDate2(date, from)
			    &&
			    clsDate::isDate1BeforeDate2(date, to)||clsDate::isDate1EqualDate2(date,to));
	
	}

	static int readIntNumber(string errorMessage= "Invalid Number, Enter again:") {
		int num;
		cin >> num;
		while (cin.fail()) {//in the cin not colud grab a value return 1;
			cin.clear();//to clear fail to become o agin
			cin.ignore(numeric_limits<streamsize>::max(),'\n');
			cout << errorMessage << endl;
			cin >> num;
		}
	                        //input is num or not?
		return num;
	}

	static int readIntNumberBetween(int from, int to, string errorMessage="Number is not within range") {

		
		int num = readIntNumber();

		if (isNumberBetween(num, from, to))
			return num;
		
		cout << errorMessage << endl;

		return readIntNumberBetween(from, to, errorMessage);


	}

	static double readDblNumber(string errorMessage= "Invalid Number, Enter again:\n") {
		double num;
		cin >> num;
		while (cin.fail()) {//in case the input not related to the DT it return 1;
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			cout << errorMessage << endl;
			cin >> num;
		}

		return num;
		
	}

	static double readDblNumberBetween(double from, double to, string errorMessage= "Number is not within range\n") {

		double num = readDblNumber();

		if (isNumberBetween(num, from, to))
			return num;

		cout << errorMessage << endl;
		return readDblNumberBetween(from, to, errorMessage);


	}

	static bool isValidDate(clsDate date) {
		return clsDate::isValidDate(date);
	}


	static string readString() {
		string s;

		getline(cin >> ws, s);

		return s;

	}

};

