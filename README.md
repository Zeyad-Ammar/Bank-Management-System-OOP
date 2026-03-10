 Bank Management System (C++ OOP Project)
A console-based Bank Management System developed in C++ using Object-Oriented Programming (OOP) principles.

The system simulates a professional banking environment where different entities interact with the system, including:

Users (Staff/Admin)
Clients (Customers)
Currencies
This project was built to practice Modular System Architecture, class relationships, and the transition from procedural programming to a clean Two-Tier Architecture.
______________________________________________________________________________________________________________________________________
(IMPORTANT SECTION):
Test Login Credentials

To access the full administrative dashboard, use:

Username: Admin
Password: 1111

This account has full permissions to access all system features.
After logging in, you can explore all the system menus and test the available functionalities.
______________________________________________________________________________________________________________________________________

 System Architecture
The system is built using a clean, layered approach where the core logic is decoupled from the user interface:

1. Business Layer (Core Classes)
clsPerson: The base class for all human entities, providing shared attributes like names and contact info.
clsBankClient: Encapsulates all banking operations (Deposit, Withdraw, Transfer).
clsBankUser: Manages system security, authentication, and bitwise permissions.
clsCurrency: Manages exchange rates and conversion logic.

2. Presentation Layer (Screens)
The system uses a modular "Screen" approach where each functionality (e.g., clsDepositScreen, clsTransferScreen) is isolated.
Inherits from a base clsScreenHeader to maintain a consistent UI/UX across the application.

 User Roles and Permissions
 Administrator / Staff
The system features a robust permission-based access control system.

Capabilities:

Client Management: Full CRUD operations (Create, Read, Update, Delete) for bank clients.
User Management: Administrative control over staff accounts and their specific permissions.
System Logs: View a "Login Register" to track system access.
Currency Exchange: Manage international rates and conversion tools.

Main Menu:

Show Client List
Add New Client
Update Client Info
Delete Client
Find Client
Transactions Menu
Manage Users
Show Login Register
Currency Exchange
Logout

 Transactions & Banking
A specialized module for handling financial movements.

Capabilities:

Validation: Secure deposit and withdrawal logic with balance overflow/underflow checks.
Liquidity Tracking: View total bank balances across all accounts.
Fund Transfers: Execute transfers between accounts with an automated Transfer Log for auditing.

 Currency Exchange
An integrated module for handling global banking requirements.

Capabilities:

Search for currencies by Country name or Currency Code.
Update exchange rates against the USD.
Currency Calculator: Perform instant conversions between any two currencies using the USD as a pivot.

 OOP Concepts Used
This project demonstrates a deep dive into core Object-Oriented Programming concepts:

Inheritance: Implementing clsPerson as a parent class to reuse logic across Users and Clients.
Encapsulation: Protecting data using private members and public __declspec properties.
Abstraction: Hiding the complexity of data processing and state management behind simple class interfaces.
Access Specifiers: Strategic use of protected and private to control class visibility.
Static Methods & Classes: Utilizing static members for utility functions and screen management to avoid unnecessary memory overhead.

 Learning Purpose
This project represents a critical milestone in my software engineering journey. It was developed to master Object-Oriented Design before moving into Database Management Systems (DBMS). By simulating data persistence and complex entity relationships manually in C++, I have gained a foundational understanding of how professional-grade systems are architected and organized.
