#pragma once

#include "clsDate.h"
#include"clsString.h"

#include<iostream>

class clsUtili
{
public:
	enum class enCharType
	{
		SMALLLETTER=1,CAPTIALLETTER,DIGIT,MIXCHARS,SPECIALCHARACTER
	};


	static void sRand() {

		srand((unsigned)time(NULL));

	}

	static int randomNumber(int From, int To) {

		return rand() % (To - From + 1)+ From;


	}

	static char getRandomCharacter(enCharType type) {

		return (type == enCharType::SMALLLETTER) ? randomNumber('a', 'z') : (type == enCharType::CAPTIALLETTER) ? randomNumber('A', 'Z') : (type == enCharType::DIGIT) ? randomNumber(0,9) : (type == enCharType::SPECIALCHARACTER) ? randomNumber(33,47) : getRandomCharacter((enCharType)randomNumber(1, 3));

	}

	static string generateWord(enCharType charType, short length) {

		string s;

		while (length--) {
			s += getRandomCharacter(charType);
	 }

		return s;

	}

	static string generateKey(enCharType chartType = enCharType::CAPTIALLETTER) {


		string key;


		key += generateWord(chartType, 4) + '-';
		key += generateWord(chartType, 4) + '-';
		key += generateWord(chartType, 4) + '-';
		key += generateWord(chartType, 4) ;



		return key;
	}

	static void generateKeys(short numberOfKeys, enCharType type) {

		for(short i=1;i<=numberOfKeys;i++) {
			cout << "key [" << i << "] : ";
			cout << generateKey(type) << endl;
		}

	}

	static void fillArrayWithRandomNumbers(int arr[100], int arrLength, int From, int To) {

		for (int i = 0; i < 100; i++) {
			arr[i] = randomNumber(From, To);
		}

	}

	static void fillArrayWithRandomWords(string arr[100], int arrLength,enCharType type,int wordLength) {

		for (int i = 0; i < arrLength; i++) {

			arr[i] = generateWord(type, wordLength);

		}

	}

	static void fillArrayWithRandomKeys(string arr[100], int arrLength, enCharType type) {

		for (int i = 0; i < arrLength; i++) {

			arr[i] = generateKey(type);

		}

	}

	template <typename x> static void swap(x& A, x& B) {
		x temp = A;
		A = B;
		B = A;
	}

    template<typename x>	static void shuffleArray(x arr[100], int arrLength) {

		for (int i = 0; i < arrLength; i++) {

			clsUtili::swap(arr[i], arr[randomNumber(0, arrLength-1)]);

		}


	}

	static string taps(short numberOfTabs) {

		string s;

		while (numberOfTabs--) {
			s += '\t';
		}

		return s;

	}

	static string encryptText(string text, short encryptKey) {

		short textLength = text.length();

		for (int i = 0; i < textLength; i++) {
			text[i] = (text[i] + encryptKey);
		}

		return text;

	}

	static string dncryptText(string text, short encryptKey) {

		short textLength = text.length();

		for (int i = 0; i < textLength; i++) {
			text[i] = (text[i] - encryptKey);
		}

		return text;

	}


	static string NumberToText(int Number)
	{

		if (Number == 0)
		{
			return "";
		}

		if (Number >= 1 && Number <= 19)
		{
			string arr[] = { "", "One","Two","Three","Four","Five","Six","Seven",
		"Eight","Nine","Ten","Eleven","Twelve","Thirteen","Fourteen",
		  "Fifteen","Sixteen","Seventeen","Eighteen","Nineteen" };

			return  arr[Number] + " ";

		}

		if (Number >= 20 && Number <= 99)
		{
			string arr[] = { "","","Twenty","Thirty","Forty","Fifty","Sixty","Seventy","Eighty","Ninety" };
			return  arr[Number / 10] + " " + NumberToText(Number % 10);
		}

		if (Number >= 100 && Number <= 199)
		{
			return  "One Hundred " + NumberToText(Number % 100);
		}

		if (Number >= 200 && Number <= 999)
		{
			return   NumberToText(Number / 100) + "Hundreds " + NumberToText(Number % 100);
		}

		if (Number >= 1000 && Number <= 1999)
		{
			return  "One Thousand " + NumberToText(Number % 1000);
		}

		if (Number >= 2000 && Number <= 999999)
		{
			return   NumberToText(Number / 1000) + "Thousands " + NumberToText(Number % 1000);
		}

		if (Number >= 1000000 && Number <= 1999999)
		{
			return  "One Million " + NumberToText(Number % 1000000);
		}

		if (Number >= 2000000 && Number <= 999999999)
		{
			return   NumberToText(Number / 1000000) + "Millions " + NumberToText(Number % 1000000);
		}

		if (Number >= 1000000000 && Number <= 1999999999)
		{
			return  "One Billion " + NumberToText(Number % 1000000000);
		}
		else
		{
			return   NumberToText(Number / 1000000000) + "Billions " + NumberToText(Number % 1000000000);
		}


	}



};

