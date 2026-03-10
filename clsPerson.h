#pragma once
#include<string>
using namespace std;
class clsPerson
{
private:
	string _FirstName;
	string _SecondName;
	string _Email;
	string _Phone;





public:
	//the constructor
	clsPerson(string FirstName, string SecondName, string Email, string Phone) {
		_FirstName = FirstName;
		_SecondName = SecondName;
		_Email = Email;
		_Phone = Phone;
	}

	string getFirstName() {
		return _FirstName;
	}

	void setFirstName(string FirstName) {
		if (FirstName.length() != 0)
			_FirstName = FirstName;
	}

	__declspec(property(get = getFirstName, put = setFirstName))string FirstName;

	string getSecondName() {
		return _SecondName;
	}

	void setSecondName(string SecondName) {
		if (SecondName.length() != 0)
			_SecondName = SecondName;
	}

	__declspec(property(get = getSecondName, put = setSecondName))string SecondName;

	string getEmail() {
		return _Email;
	}

	void setEmail(string Email) {
		if (Email.length() != 0)
			_Email = Email;
	}

	__declspec(property(get = getEmail, put = setEmail))string Email;


	string getPhone() {
		return _Phone;
	}

	void setPhone(string Phone) {
		if (Phone.length() != 0)
			_Phone = Phone;
	}

	__declspec(property(get = getPhone, put = setPhone))string Phone;


	string fullName() {
		return FirstName + " " + SecondName;
	}



};

