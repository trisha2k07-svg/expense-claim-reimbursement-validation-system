Expense Claim Reimbursement System
📌 Project Overview

The Expense Claim Reimbursement System is a console-based application developed using C++. It helps organizations manage employee expense claims by allowing users to submit, validate, search, and display reimbursement claims.

The system automatically validates expense claims based on predefined rules and determines whether a claim should be approved or rejected. It also stores submitted claim details in a text file (claims.txt).

🎯 Objectives
To simplify the employee expense reimbursement process.
To validate expense claims automatically.
To prevent duplicate claim IDs.
To maintain records of submitted claims.
To generate a summary of approved and rejected claims.
🛠️ Technologies Used
Programming Language: C++
Concepts Used: Object-Oriented Programming (OOP)
File Handling: C++ File Handling (fstream)
Libraries:
iostream
fstream
string
iomanip
✨ Features
Submit New Expense Claim
Enter Claim ID.
Enter Employee Name.
Select Expense Category.
Enter Expense Amount.
Specify receipt availability.
Automatic Claim Validation

The system validates claims according to the following conditions:

Display All Claims
Displays all submitted claims with their details and validation status.
Search Claim
Searches for an expense claim using its unique Claim ID.
Reimbursement Summary
Displays total claims.
Displays approved claims.
Displays rejected claims.
Calculates total approved reimbursement.
Duplicate Claim Prevention
Prevents submission of claims with duplicate IDs during the current program execution.
File Handling
Saves submitted claim details in claims.txt.
Uses append mode to preserve previously saved records.
📂 Project Structure
text
Expense-Claim-Reimbursement-System/
│
├── main.cpp
├── claims.txt
└── README.md


File Description:

main.cpp – Contains the complete C++ source code.
claims.txt – Stores submitted expense claim records.
README.md – Contains project documentation.
📋 Expense Categories

The system supports the following expense categories:

Travel
Food
Accommodation
Medical
Other
⚙️ How to Run the Project
Step 1: Install a C++ Compiler

Install any C++ compiler, such as:

GCC / G++
MinGW
Code::Blocks
Visual Studio
Step 2: Clone the Repository
bash
git clone https://github.com/your-username/Expense-Claim-Reimbursement-System.git

Step 3: Navigate to the Project Directory
bash
cd Expense-Claim-Reimbursement-System

Step 4: Compile the Program
bash
g++ main.cpp -o expense_system

Step 5: Run the Program

Windows:

bash
expense_system.exe


Linux / macOS:

bash
./expense_system

🖥️ Main Menu
text
====================================
 EXPENSE CLAIM REIMBURSEMENT SYSTEM
====================================

========== MAIN MENU ==========
1. Submit New Expense Claim
2. Display All Claims
3. Search Claim
4. Reimbursement Summary
5. Exit

Enter Your Choice:

🧠 Object-Oriented Programming Concepts

This project demonstrates the following OOP concepts:

Classes and Objects: Uses ExpenseClaim and ReimbursementSystem classes to organize the program.
Encapsulation: Keeps data members private and accesses them through public member functions.
Constructors: Initializes claim details with default values.
Member Functions: Performs operations such as input, validation, searching, and displaying claims.
Arrays of Objects: Stores multiple expense claims using an array of ExpenseClaim objects.
💾 Data Storage

All submitted claims are stored in a text file named claims.txt.

Each record contains:

Claim ID
Employee Name
Expense Category
Expense Amount
Claim Status
Validation Remarks
🚀 Future Enhancements
Add employee login and authentication.
Implement administrator approval.
Add permanent claim loading from the file.
Generate detailed reimbursement reports.
Improve input validation and error handling.
Use a database for storing claim records.
👨‍💻 Author

Developed by: [Trisha saini]

📜 License

This project is developed for educational purposes as a C++ Object-Oriented Programming project.
