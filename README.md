<h1>Bank Management System (C++ OOP Project)</h1>
A console-based Bank Management System developed in C++ using Object-Oriented Programming (OOP) principles.

The system simulates a professional banking environment where different entities interact with the system, including:

Users (Staff/Admin)
Clients (Customers)
Currencies
This project was built to practice Modular System Architecture, class relationships, and the transition from procedural programming to a clean Two-Tier Architecture.
______________________________________________________________________________________________________________________________________
<h2>(IMPORTANT SECTION)</h2>
Test Login Credentials

To access the full administrative dashboard, use:

Username: Admin<br>
Password: 1111

This account has full permissions to access all system features.
After logging in, you can explore all the system menus and test the available functionalities.
______________________________________________________________________________________________________________________________________

<h3>System Architecture</h3>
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

<h3>Capabilities</h3>

Client Management: Full CRUD operations (Create, Read, Update, Delete) for bank clients.
User Management: Administrative control over staff accounts and their specific permissions.
System Logs: View a "Login Register" to track system access.
Currency Exchange: Manage international rates and conversion tools.

<h3>Main Menu</h3>

<img width="549" height="563" alt="image" src="https://github.com/user-attachments/assets/a57b95ff-b3e2-4787-9e80-9fcbca372919" />

<h3>Transactions & Banking</h3>
 <img width="564" height="514" alt="image" src="https://github.com/user-attachments/assets/68bdb34f-ae5d-45db-be2b-e864a8cd8347" />

A specialized module for handling financial movements.

<h4>Capabilities</h4>

Validation: Secure deposit and withdrawal logic with balance overflow/underflow checks.
Liquidity Tracking: View total bank balances across all accounts.
Fund Transfers: Execute transfers between accounts with an automated Transfer Log for auditing.

 <h3>Currency Exchange</h3>
 <img width="568" height="449" alt="image" src="https://github.com/user-attachments/assets/5e52a9bf-6275-43ab-b790-f41f274f1577" />

An integrated module for handling global banking requirements.

<h4>Capabilities</h4>

Search for currencies by Country name or Currency Code.
Update exchange rates against the USD.
Currency Calculator: Perform instant conversions between any two currencies using the USD as a pivot.

<h3>OOP Concepts Used</h3>
This project demonstrates a deep dive into core Object-Oriented Programming concepts:

Inheritance: Implementing clsPerson as a parent class to reuse logic across Users and Clients.<br>
Encapsulation: Protecting data using private members and public __declspec properties.<br>
Abstraction: Hiding the complexity of data processing and state management behind simple class interfaces.<br>
Access Specifiers: Strategic use of protected and private to control class visibility.<br>
Static Methods & Classes: Utilizing static members for utility functions and screen management to avoid unnecessary memory overhead.

<h3>Learning Purpose</h3>
This project represents a critical milestone in my software engineering journey. It was developed to master Object-Oriented Design before moving into Database Management Systems (DBMS). By simulating data persistence and complex entity relationships manually in C++, I have gained a foundational understanding of how professional-grade systems are architected and organized.

<h3>Getting Started</h3>
 Prerequisites:
<li>Windows OS</li>
<li>Visual studio Community</li>
<li>Download the project or clone it</li>
<li>Build the project then run it.</li>
