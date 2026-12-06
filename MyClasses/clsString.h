#pragma once
#include<iostream>
#include<vector>
#include<string>
#include<fstream>
using namespace std;
class clsString
{
private:
	string _value;
public:

	clsString() {
		_value = "";
	}

	clsString(string value) {
		_value = value;
	}

	void setValue(string value) {
		_value = value;
	}

	string getValue() {
		return _value;
	}

	__declspec(property(get = getValue, put = setValue)) string value;

   static	int length(string s1) {
		return s1.length();
	}

   int length() {
	   return _value.length();
   }

  static short countWords(string s1) {
	   short pos;
	   short counter{ 0 };
	   while ((pos = s1.find(' ')) != s1.npos) {

		   if (pos != 0) {
			   counter++;
		   }
		   s1.erase(0, pos + 1);
		   
	   }
	   if (!s1.empty()) {
		   counter++;
	   }

	   return counter;
   }

  short countWords() {
	return  countWords(_value);
  }

  static string upperFirstLetterOfEachWord(string s1) {

	  bool isFirstLetter = 1;

	  for (short i = 0; i < s1.length(); i++) {
		  if (s1[i] != ' ' && isFirstLetter) {
			  s1[i] = toupper(s1[i]);
		  }

		  isFirstLetter = (s1[i] == ' ') ? 1 : 0;
	  }


	  return s1;
  }


  void upperFirstLetterOfEachWord() {
	  _value= upperFirstLetterOfEachWord(_value);
  }

  static string lowerFirstLetterOfEachWord(string s1) {

	  bool isFirstLetter = 1;

	  for (short i = 0; i < s1.length(); i++) {
		  if (s1[i] != ' ' && isFirstLetter) {
			  s1[i] = toupper(s1[i]);
		  }

		  isFirstLetter = (s1[i] == ' ') ? 1 : 0;
	  }

	  return s1;

  }

  void lowerFirstLetterOfEachWord() {
	  _value= lowerFirstLetterOfEachWord(_value);
  }

  static string lowerAllString(string s1) {

	  for (short i = 0; i < s1.length(); i++) {
	
			  s1[i] = tolower(s1[i]);
		 
	  }

	  return s1;


  }

  void lowerAllString() {
	  _value= lowerAllString(_value);
  }

  static string upperAllString(string s1) {
	  for (short i = 0; i < s1.length(); i++) {
		  s1[i] = toupper(s1[i]);
	  }

	  return s1;
  }

  void upperAllString() {
	  _value = upperAllString(_value);
  }

  static char invertLetterCase(char c) {
	 
	  return  (isupper(c)) ? tolower(c) : toupper(c);

  }

  static string invertAllLettersCase(string s1) {
	  for (short i = 0; i < s1.length(); i++) {
		  s1[i] = invertLetterCase(s1[i]);
	  }

	  return s1;
  }

  void invertAllLettersCase() {
	 _value= invertAllLettersCase(_value);
  }

  enum class enWhatToCount
  {
	SMALLLETTERS,CAPITALLETTERS,ALL
  };

  static short countLetters(string s1,enWhatToCount letterCase=enWhatToCount::ALL) {
	  short counter = 0;
	 
	  if (letterCase == enWhatToCount::ALL) {
		  return s1.length();
	  }

	  if(letterCase==enWhatToCount::SMALLLETTERS)
	  for (short i = 0; i < s1.length(); i++) {
		  if (islower(s1[i]))
			  counter++;
	  }

	  if (letterCase == enWhatToCount::CAPITALLETTERS)
		  for (short i = 0; i < s1.length(); i++) {
			  if (isupper(s1[i]))
				  counter++;
		  }

	  return counter;

  }

  static short countCapitalLetters(string s1) {
	  return countLetters(s1, enWhatToCount::CAPITALLETTERS);
  }

  short countCapitalLetters() {
	  return countCapitalLetters(_value);
  }

  static short countSmallLetters(string s1) {
	  return countLetters(s1, enWhatToCount::SMALLLETTERS);
  }

  short countSmallLetters() {
	  return countSmallLetters(_value);
  }

  static short countSpecificLetter(string s1, char c, bool matchCase = 1) {

	 short counter{ 0 };
	  if(matchCase)
	  for (short i = 0; i < s1.length(); i++) {
		  if (s1[i] == c)
			  counter++;
	  }
	  else {

		  for (short i = 0; i < s1.length(); i++) {
			  if (tolower(s1[i]) ==tolower( c))
				  counter++;
		  }

	  }

	  return counter;

  }
  
  short countSpecificLetter(char c, bool matchCase = 1) {
	  return countSpecificLetter(c, matchCase);
  }
  

  static bool isVowel(char c) {
	 
	  c = tolower(c);
	  if (c == 'a' || c == 'i' || c == 'e' || c == 'o' || c == 'u')
		  return 1;
	  else
		  return 0;

     }

  static short countVowels(string s1) {
	 
	  short counter{ 0 };
	
	  for (short i = 0; i < s1.length(); i++) {
		  if (isVowel(s1[i])) {
			  counter++;
		  }
	  }

	  return counter;
  }

  short countVowels() {
	  return countVowels(_value);
  }

  static vector<string> split(string s1, string delim) {
	  short pos;
	  string word;
	  vector<string> vWords;
	  while ((pos = s1.find(delim)) != s1.npos) {
		  word = s1.substr(0, pos);
		//  if (word != "") {
			  vWords.push_back(word);
		//  }

		  s1.erase(0, pos + delim.length());

	  }

	  if (s1 != "") {
		  vWords.push_back(s1);
	  }


	  return vWords;
  }

  vector<string> split(string delim) {
	return  split(_value, delim);
  }

  static string trimLeft(string s1) {
	  for (short i = 0; i < s1.length(); i++) {
		 
		  if (s1[i] != ' ')  {
			  return s1.substr(i, s1.length()-i);
		  }

	  }

	  return "";

  }

  void trimLeft() {
	  _value= trimLeft(_value);
  }

  static string trimRight(string s1) {

	  for (short i = s1.length() - 1; i >= 0; i--) {
		  if (s1[i] != ' ') {
			  return s1.substr(0, i + 1);
		  }
	  }

	  return "";
  }

  void trimRight() {
	  _value= trimRight(_value);
  }

  static string trim(string s1) {

	  return trimRight(trimLeft(s1));

  }

  void trim() {
	  _value = trim(_value);
  }

  static string joinString(vector<string> vString, string delim) {
	  string s1 ;
	  for (string word : vString) {
		  s1 +=  word + delim;
	  }

	  return s1.substr(0,s1.size()-delim.size());
  }

  static string joinString(string arrString[], string delim) {
	  
	  string s1 = arrString[0];
	  for (short i = 1; i < arrString->size();i++) {

		  s1 +=delim + arrString[i];

	  }

	  return s1;

  }

  static string reverseWordsInString(string s1) {
	 
	  vector<string> vWords = split(s1," ");
	  s1 = "";
	  vector<string>::iterator iter = vWords.end();

	  while (iter != vWords.begin()) {
		  iter--;//always should decrase on on thd iterator 
		  //who point to the end to avoid the error of out of range
		  s1 += *iter + " ";
		 
	  }

	  return s1.substr(0, s1.length() - 1);

	  
  }

  void reverseWordsInString() {
	  _value = reverseWordsInString(_value);
  }

  static string replaceWord(string s1,string replacedWord,string replacingWord,bool matchCase=1){
	  vector<string> vWords = split(s1, " ");
	  if (matchCase) 
		  for (string& s : vWords) {
			  if (s == replacedWord)
				  s = replacingWord;
		  }

	  else 
		  for (string& s : vWords) {
			  if (lowerAllString(s) == lowerAllString(replacedWord))
				  s = replacingWord;
		  }

	 
	  s1 = joinString(vWords, " ");
	  


	  return s1;

  }

  void  replaceWord(string replacedWord, string replacingWord, bool matchCase = 1) {
	  _value = replaceWord(_value, replacedWord, replacingWord, matchCase);
  }

  static string RemovePunctuations(string S1)
  {

	  string S2 ;

	  for (short i = 0; i < S1.length(); i++)
	  {
		  if (!ispunct(S1[i]))
		  {
			  S2 += S1[i];
		  }
	  }

	  return S2;

  }

  void RemovePunctuations()
  {
	  _value = RemovePunctuations(_value);
  }

  

};

