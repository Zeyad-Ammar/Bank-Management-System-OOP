#pragma once
#include<iostream>
#include"clsScreenHeader.h"
#include"MyClasses/clsInputValidate.h"
#include"clsListUsersScreen.h"
#include"clsAddNewUserScreen.h"
#include"clsDeleteUserScreen.h"
#include"clsUpdateUserScreen.h"
#include"clsFindUserScreen.h"

class clsManageUsersScreen:protected clsScreenHeader
{
private:


	static int _readManageUserOption() {
		cout << setw(37) << "" << "Enter the option u want [ 1 to 6 ] : ";
		int option = clsInputValidate::readIntNumberBetween(1, 6);
		return option;
	}

	enum class enManageUsersOptions
	{
		LISTUSERS=1,ADDNEWUSER,DELETEUSER,UPDATEUSER,FINDUSER,MAINMENU

	};

	static void _showListUsersScreen() {
		//cout << "users list screen will be here\n";
		clsListUsersScreen::showListUsersScreen();

	}

	static void _showAddUserScreen() {
		//cout << "Add Users screen will be here\n";
		clsAddNewUserScreen::showAddNewUserScreen();
	}

	static void _showDeleteUserScreen() {
	//	cout << "Delete user Screen will be here\n";
		clsDeleteUserScreen::showDeleteUserScreen();
	}

	static void _showUpdateUserScreen() {
	//	cout << "update user screen will be here\n";
		clsUpdateUserScreen::showUpdateUserScreen();
	}

	static void _showFindUserScreen() {
	//	cout << "find user screen will be here\n";
		clsFindUserScreen::showFindUserScreen();
	}

	static void _backToManageUsersScreenMenu() {
		
		//cout << "Enter Any Key To Back To Manage Users Screen\n";
		system("pause>0");
		showManageUsersScreen();
	}

	static void _performManageUsersOptions(enManageUsersOptions option) {

		switch (option)
		{
		case clsManageUsersScreen::enManageUsersOptions::LISTUSERS:
			system("cls");
			_showListUsersScreen();
			_backToManageUsersScreenMenu();

			break;
		case clsManageUsersScreen::enManageUsersOptions::ADDNEWUSER:
			system("cls");
			_showAddUserScreen();
			_backToManageUsersScreenMenu();
			break;
		case clsManageUsersScreen::enManageUsersOptions::DELETEUSER:
			system("cls");
			_showDeleteUserScreen();
			_backToManageUsersScreenMenu();
			break;
		case clsManageUsersScreen::enManageUsersOptions::UPDATEUSER:
			system("cls");
			_showUpdateUserScreen();
			_backToManageUsersScreenMenu();
			break;
		case clsManageUsersScreen::enManageUsersOptions::FINDUSER:
			system("cls");
			_showFindUserScreen();
			_backToManageUsersScreenMenu();
			break;
		case clsManageUsersScreen::enManageUsersOptions::MAINMENU:
			//it will back automatic cuz it will pop this function call then back to the main menu
			break;
		default:
			break;
		}

	}
public:


	static void showManageUsersScreen() {
		system("cls");

		if (!checkAccessRights(clsBankUser::MANAGEUSERS)) {
			return; //end the function excution
		}

		showScreenHeader("Manage Users Screen");

		
		cout << left;
		cout << setw(37) << "" << "========================================\n";
		cout << setw(37) << "" << "              Main Menu\n";
		cout << setw(37) << "" << "========================================\n";
		cout << setw(37) << "" << "[1] List Users\n";
		cout << setw(37) << "" << "[2] Add New User\n";
		cout << setw(37) << "" << "[3] Delete User\n";
		cout << setw(37) << "" << "[4] Update User\n";
		cout << setw(37) << "" << "[5] Find User\n";
		cout << setw(37) << "" << "[6] Main Menu\n";
		cout << setw(37) << "" << "========================================\n";
		_performManageUsersOptions((enManageUsersOptions)_readManageUserOption());


	}


};

