#pragma once
#include<ctime>
#include<iostream>
#include"clsString.h"
#include<string>
#include<iomanip>
#pragma warning (disable: 4996)
using namespace std;
class clsDate
{
private:
	short _day{ 1 };
	short _month{ 1 };
	short _year{ 1900 };

public:

	clsDate() {
		time_t t = time(0);

		tm* ltm = localtime(&t);

		_year = ltm->tm_year + 1900;
		_month = ltm->tm_mon + 1;
		_day = ltm->tm_mday;


	}

	static string getCurrentTime() {
		time_t t = time(0);

		tm* ltm = localtime(&t);
		string cTime;
		cTime +=to_string( ltm->tm_hour) + ":";
		cTime += to_string(ltm->tm_min) + ":";
		cTime += to_string(ltm->tm_sec);

		return cTime;

	}

	clsDate(string sDate) {
		vector<string> vDate = clsString::split(sDate, "/");

		_day = stoi(vDate[0]);
		_month = stoi(vDate[1]);
		_year = stoi(vDate[2]);


	}

	clsDate(short day, short month, short year) {
		_day = day;
		_month = month;
		_year = year;

	}

	clsDate(short dayOrderInYear, short year) {

		//to get month

		clsDate date = getDateFromDayOrderInYear(dayOrderInYear, year);

		_day = date._day;
		_month = date._month;
		_year = date._year;



	}

	void SetDay(short Day) {
		_day = Day;
	}

	short GetDay() {
		return _day;
	}

	__declspec(property(get = GetDay, put = SetDay)) short Day;

	void SetMonth(short Month) {
		_month = Month;
	}

	short GetMonth() {
		return _month;
	}

	__declspec(property(get = GetMonth, put = SetMonth)) short Month;


	void SetYear(short Year) {
		_year = Year;
	}

	short GetYear() {
		return _year;
	}

	__declspec(property(get = GetYear, put = SetYear)) short Year;

	static clsDate getDateFromDayOrderInYear(short dayOrderInYear, short year) {

		clsDate date;
		date._year = year;
		date._month = 1;
		short mN = 1;
		short mDays = monthDays(mN, year);
		while (dayOrderInYear > mDays) {


			date._month++;
			dayOrderInYear -= mDays;


			mN++;
			mDays = monthDays(mN, year);
		}

		date._day = dayOrderInYear;
		return date;

	}

	static bool isLeap(short year) {
		return (year % 400 == 0) ? 1 : (year % 4 == 0 && year % 100 != 0) ? 1 : 0;
	}

	static short monthDays(short month, short year) {

		if (month < 1 || month>12)
			return  0;


		short arrMDays[]{ 31,29,31,30,31,30,31,31,30,31,30,31 };

		return (month == 2) ? (isLeap(year)) ? 29 : 28 : arrMDays[month - 1];
	}

	short monthDays() {
		return monthDays(_month, _year);
	}

	void print() {
		cout << dateToString() << endl;
	}

	static string dateToString(clsDate date) {
		return to_string(date.Day) + '/' + to_string(date.Month) + '/' + to_string(date.Year);

	}

	string dateToString() {
		return dateToString(*this);
	}

	static clsDate getSystemDate() {

		clsDate date;
		time_t t = time(0);

		tm* ltm = localtime(&t);

		date._year = ltm->tm_year + 1900;
		date._month = ltm->tm_mon + 1;
		date._day = ltm->tm_mday;

		return date;
	}

	static bool isValidDate(clsDate date) {

		if (date.Day<1 || date.Day>monthDays(date.Month, date.Year))
			return 0;

		if (date.Month < 1 || date.Month>12)
			return 0;

	}

	bool isValid() {
		return isValidDate(*this);
	}

	static short numberOfDaysInAYear(short year) {
		return (isLeap(year)) ? 366 : 365;
	}

	short  numberOfDaysInAYear()
	{
		return numberOfDaysInAYear(_year);
	}

	static short numberOfHoursInAYear(short year) {
		return   numberOfDaysInAYear(year) * 24;
	}

	short numberOfHoursInAYear() {
		return numberOfHoursInAYear(_year);
	}

	static int numberOfMinutesInAYear(short year) {
		return numberOfHoursInAYear(year) * 60;
	}

	int numberOfMinutesInAYear() {
		return numberOfMinutesInAYear(_year);
	}

	static int numberOfSecondsInAYear(short year) {
		return numberOfMinutesInAYear(year) * 60;
	}

	int numberOfSecondsInAYear()
	{
		return numberOfSecondsInAYear(_year);
	}

	static short numberOfHoursInAMonth(short month, short year) {
		return monthDays(month, year) * 24;
	}

	short numberOfHoursInAMonth() {

		return monthDays(_month, _year);

	}

	static int numberOfMinutesInAMonth(short month, short year) {

		return numberOfHoursInAMonth(month, year) * 60;

	}

	int numberOfMinutesInAMonth() {

		return numberOfMinutesInAMonth(_month, _year);

	}

	static int numberOfSecondsInAMonth(short month, short year) {

		return numberOfMinutesInAMonth(month, year) * 60;

	}

	int numberOfSecondsInAMonth()
	{
		return numberOfSecondsInAMonth(_month, _year);
	}

	static short dayOfWeekOrder(short day, short month, short year) {

		short k = day;
		if (month == 1 || month == 2)
			year--;

		short d = year % 100;
		short c = year / 100;

		short arr[]{ 11,12,1,2,3,4,5,6,7,8,9,10 };
		short m = arr[month-1];

		return int(k + ((13 * m - 1) / 5) + d + (d / 4) + (c / 4) - 2 * c)%7;
     //0:sun,1:mon ...etc


	}

	short dayOfWeekOrder() {
		return dayOfWeekOrder(_day, _month, _year);
	}

	static string dayShortName(short dayOfWeekOrder) {
		string arr[]{ "Sun","Mon","Tue","Wed","Thu","Fri","Sat" };

		return arr[dayOfWeekOrder];

	}

	static string dayShortName(short day,short month,short year) {
	
		return dayShortName(dayOfWeekOrder(day, month, year));

	}

	string dayShortName() {
		return dayShortName(_day, _month, _year);
	}

	static string monthShortName(short month) {
		string arr[]{ "Jun","Feb","Mar","Apr","May","Jun","Jul","Agu","Sep","Oct","Nov","Dec" };
		return arr[month - 1];
	}

	string monthShortName() {
		return monthShortName(_month);
	}

	static void printMonthCalendar(short month, short year) {

		printf( "________________%s________________\n",monthShortName(month).c_str());
		cout<<left <<setw(5)<< "Sun" << setw(5) << "Mon" << setw(5) << "Tue" << setw(5) << "Wed" << setw(5) << "Thu" << setw(5) << "Fri" << setw(5) << "Sat" << endl;

		//jumb to the start place
		short i = dayOfWeekOrder(1, month, year);
		while (i>0) {
			cout << setw(5) << " ";
			i--;
		}

		for (short i = 1; i <= monthDays(month, year); i++) {
			cout << setw(5) << i;
			if (dayOfWeekOrder(i, month, year) == 6)
				cout << endl;
		}
		cout << endl;
		cout << "___________________________________\n";


	}

	void printMonthCalendar() {
		printMonthCalendar(_month, _year);
	}

	static void printYearCalendar(short year) {
		printf("\n  _________________________________\n\n");
		printf("           Calendar - %d\n", year);
		printf("  _________________________________\n");

		
		for (short i = 1; i <= 12; i++)
		{
			printMonthCalendar(i, year);
			cout << endl;
		}
	}

	void printYearCalendar() {
		printYearCalendar(_year);
	}

	static short daysFromTheBeginingOfTheYear(short day, short month, short year) {
		short counter{ 0 };
		//add all months days before the current month
		for (short i = 1; i < month; i++) {
			counter += monthDays(month, year);
		}
		//add the current month days passsed
		counter += day;


		return counter;
	}

	short daysFromTheBeginingOfTheYear() {
		return daysFromTheBeginingOfTheYear(_day, _month, _year);
	}

	void addDays(short days) {
		_day += days;
		while (_day > monthDays(_month, _year)) {
			_day -= monthDays(_month, _year);
			
			if (_month < 12) {
				_month++;
			}
			else {
				_month = 1;
				_year++;
			}
			

		}
	}

	static bool isDate1BeforeDate2(clsDate date1, clsDate date2) {

		return (date1._year < date2._year) ? 1 : (date1._year == date2._year&&date1._month < date2._month) ? 1 : (date1._year == date2._year&& date1._month == date2._month&&date1._day < date2._day) ? 1 : 0;


	}

	bool isDate1BeforeDate2(clsDate date2) {
		return isDate1BeforeDate2(*this,date2);
	}

	static bool isDate1EqualDate2(clsDate date1, clsDate date2) {

		return (date1.Day == date2.Day && date1.Month == date2.Month && date1.Year == date2.Year) ? 1 : 0;

	}

	bool isDate1EqualDate2(clsDate date2) {
		return isDate1EqualDate2(*this, date2);
	}

	static bool isLastDayInMonth(clsDate date) {

		return (date.Day == monthDays(date.Month, date.Year));

	}

	bool isLastDayInMonth() {
		return isLastDayInMonth(*this);
	}

	static bool isLastMonthInYear(short month) {
		return (month == 12);
	}

	static clsDate addOneDay(clsDate date) {
		
		if (isLastDayInMonth(date)) {
			date.Day = 1;
			if (isLastMonthInYear(date.Month)) {
				
				date.Month = 1;
				date.Year++;
			}
			else {
				
				date.Month++;
			}
		}
		else {
			date.Day++;
		}

		return date;

	}

	void addOneDay() {
		*this = addOneDay(*this);
	}

	static void swapDates(clsDate &date1, clsDate &date2) {
		clsDate temp = date1;
		date1 = date2;
		date2 = temp;
	}

	static int getDifferenceInDays(clsDate date1, clsDate date2,bool includeEndDay=0) {
		int counter{ 0 };
		short swapFlag = 1;

		if (!isDate1BeforeDate2(date1, date2)) {
			swapDates(date1, date2);
			swapFlag = -1;
		}

		while (isDate1BeforeDate2(date1, date2)) {
			date1=addOneDay(date1);
			counter++;
		}

		return (includeEndDay) ? swapFlag* ++counter : swapFlag*counter ;

	}

	int getDifferenceInDays(clsDate date2, bool includeEndDay = 0) {
		return getDifferenceInDays(*this, date2, includeEndDay);
	}

	static short calculateMyAgeInDays(clsDate myBirthDay) {

		clsDate now = getSystemDate();

		return getDifferenceInDays(myBirthDay, now, 1);

	}

	static void increaseDateByOneWeek(clsDate &date) {
		short weekDays = 7;
	
		while (weekDays--) {
			date = addOneDay(date);
		}

	}

	void increaseDateByOneWeek() {
		increaseDateByOneWeek(*this);
	}

	static clsDate increaseDateByXWeeks(short weeks, clsDate date) {

		while (weeks--) {
			increaseDateByOneWeek(date);
		}

		return date;

	}

	void increaseDateByXWeeks(short weeks) {
		*this = increaseDateByXWeeks(weeks, *this);
	}

	static void increaseDateByOneMonth(clsDate& Date) {

		if (Date.Month == 12)
		{
			Date.Month = 1;
			Date.Year++;
		}
		else
		{
			Date.Month++;
		}

		//last check day in date should not exceed max days in the current month
		// example if date is 31/1/2022 increasing one month should not be 31/2/2022, it should
		// be 28/2/2022
		short NumberOfDaysInCurrentMonth = monthDays(Date.Month, Date.Year);
		if (Date.Day > NumberOfDaysInCurrentMonth)
		{
			Date.Day = NumberOfDaysInCurrentMonth;
		}

	}

	void increaseDateByOneMonth() {
		increaseDateByOneMonth(*this);
	}

	void increaseDateByXMonth(short months) {
		while(months--)
		increaseDateByOneMonth(*this);
	}

	static void increaseDateByOneYear(clsDate& date) {
		date.Year++;
	}

	void increaseDateByOneYear() {
		increaseDateByOneYear(*this);
	}

	static void increaseDateByXYear(short years,clsDate& date) {
		date.Year += years;
	}

	void increaseDateByXYear(short years) {
		increaseDateByXYear(years, *this);
	}

	static void increaseDateByOneDecade(clsDate &date) {

		date.Year += 10;

	}

	void increaseDateByOneDecade() {
		increaseDateByOneDecade(*this);
	}

	static void increaseDateByXDecade(short decades,clsDate& date) {

		date.Year += 10 * decades;

	}

	void increaseDateByXDecade(short decades) {
		increaseDateByXDecade(decades,*this);
	}

	static void increaseDateByOneCentury(clsDate& date) {
		date.Year += 100;
	}

	void increaseDateByOneCentury() {
		increaseDateByOneCentury(*this);
	}

	static void increaseDateByOneMillennium(clsDate& date) {
		date.Year += 1000;
	}

	void increaseDateByOneMillennium() {
		increaseDateByOneMillennium(*this);
	}

	static clsDate decreaseDateByOneDay(clsDate date) {

		if (date.Day == 1) {

			if (date.Month == 1) {

				
				date.Month = 12;
				date.Year--;
			}
			else {
				date.Month--;
			}

			date.Day = monthDays(date.Month,date.Year);
		
		}
		else {
			date.Day--;
		}

		return date;

	}

	void decreaseDateByOneDay() {
		*this = decreaseDateByOneDay(*this);
	}

	static void decreaseDateByOneWeek(clsDate& date) {

		short weekDays = 7;

		while (weekDays--) {
		   date=decreaseDateByOneDay(date);
		}


	}

	void decreaseDateByOneWeek() {

		decreaseDateByOneWeek(*this);


	}

	static void decreaseDateByXWeeks(short weeks, clsDate& date) {
		while(weeks--)
		decreaseDateByOneWeek(date);
	}

	void decreaseDateByXWeeks(short weeks) {
		decreaseDateByXWeeks(weeks, *this);
	}

	static void decreaseDateByOneMonth(clsDate& date) {

		if (date.Month == 1) {
			date.Month = 12;
			date.Year--;
		}
		else {
			date.Month--;
		}

		//check days validation
		short monthD = monthDays(date.Month, date.Year);
		if (date.Day > monthD) {
			date.Day = monthD;
		}

	}

	void decreaseDateByOneMonth() {
		decreaseDateByOneMonth(*this);
	}

	static void decreaseDateByXDays(short days, clsDate& date) {

		while (days--)
			date=decreaseDateByOneDay(date);

	}

	void decreaseDateByXDays(short days) {
		decreaseDateByXDays(days, *this);
	}

	static void decreaseDateByXMonths(short months, clsDate& date) {

		while (months--)
			decreaseDateByOneMonth(date);

	}

	void decreaseDateByXMonths(short months) {
		decreaseDateByXMonths(months,*this);
	}

	static void decreaseDateByOneYear(clsDate& date) {
		date.Year--;
	}

	void decreaseDateByOneYear() {
		this->Year--;
	}

	static void decreaseDateByXYears(short years, clsDate& date) {
		date.Year -= years;
	}

	void decreaseDateByXYears(short years) {
		decreaseDateByXYears(years, *this);
	}

	static void decreaseDateByOneDecade(clsDate& date) {
		date.Year -= 10;
	}

	void decreaseDateByOneDecade() {
		decreaseDateByOneDecade(*this);
	}

	static void decreaseDateByXDecades(short decades, clsDate& date) {
		date.Year -= decades * 10;
	}

	void decreaseDateByXDecades(short decades) {
		decreaseDateByXDecades(decades, *this);
	}

	static void decreaseDateByOneCentury(clsDate& date) {
		date.Year -= 100;
	}

	void decreaseDateByOneCentury() {
		decreaseDateByOneCentury(*this);
	}

	static void decreaseDateByOneMillennium(clsDate& date) {
		date.Year -= 1000;
	}

	void decreaseDateByOneMillennium() {
		decreaseDateByOneMillennium(*this);
	}

	static bool isEndOfWeek(clsDate date) {
		//as the end of the week is thursday
		return (dayOfWeekOrder(date.Day, date.Month, date.Year) == 6);
	}

	bool isEndOfWeek() {
		return isEndOfWeek(*this);
	}

	static bool isWeekEnd(clsDate date) {
		short dayOrder = dayOfWeekOrder(date.Day, date.Month, date.Year);
		return (dayOrder == 6 || dayOrder == 5);
	}

	bool isWeekEnd() {
		return isWeekEnd(*this);
	}

	static bool isBusinessDay(clsDate date) {
		return  (!isWeekEnd(date));
	}

	bool isBusinessDay() {
		return isBusinessDay(*this);
	}

	static short daysUntilTheEndOfWeek(clsDate date) {

		return 6 - dayOfWeekOrder(date.Day,date.Month,date.Year);

	}

	short daysUntilTheEndOfWeek() {
		return daysUntilTheEndOfWeek(*this);
	}

	static short daysUntilTheEndOfMonth(clsDate date) {
		return monthDays(date.Month, date.Year) - date.Day;
	}

	short daysUntilTheEndOfMonth() {
		return daysUntilTheEndOfMonth(*this);
	}

	static short daysUntilTheEndOfYear(clsDate date) {
		clsDate endOfYear;
		endOfYear.Day = 31;
		endOfYear.Month = 12;
		endOfYear.Year = date.Year;

		return getDifferenceInDays(endOfYear, date, true);
	}

	short daysUntilTheEndOfYear() {
		return daysUntilTheEndOfYear(*this);
	}

	static short calculateBusinessDays(clsDate dateFrom, clsDate dateTo) {
		short counter{ 0 };
		while (!isDate1BeforeDate2(dateFrom, dateTo)) {
			if (isBusinessDay(dateFrom))
				counter++;

			dateFrom=addOneDay(dateFrom);
		}

		return counter;

	}

	static short calcuateVacationDays(clsDate dateFrom, clsDate dateTo) {
		//vacation means work days that you not work
	
		return calculateBusinessDays(dateFrom,dateTo);

	}


	static clsDate calculateVacationReturnDate(clsDate startDate,short vacationDays) {
		short weekEndCounter{ 0 };

		while (vacationDays) {
			if (!isWeekEnd(startDate)) {
				vacationDays--;
			}
			startDate = addOneDay(startDate);

		}

		return startDate;
	}

	static bool isDate1AfterDate2(clsDate date1, clsDate date2) {

		return !(isDate1BeforeDate2(date1, date2) || isDate1EqualDate2(date1, date2));

	}


	bool isDateAfterDate2(clsDate date2) {
		return isDate1AfterDate2(*this, date2);
	}

	enum class  enDateCompare
	{
		BEFORE=-1,EQUAL=0,AFTER=1
	};

	static enDateCompare compareDates(clsDate date1, clsDate date2) {

		if (isDate1AfterDate2(date1, date2))
			return enDateCompare::AFTER;

		if (isDate1BeforeDate2(date1, date2))
			return enDateCompare::BEFORE;

		
			return enDateCompare::EQUAL;



	}

	enDateCompare compareDates(clsDate date2) {

		return compareDates(*this, date2);


	}

};

