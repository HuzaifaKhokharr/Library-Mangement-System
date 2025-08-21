📚 Library Management System (C++ OOP Project)
📖 Overview

This project is a Library Management System built in C++ using Object-Oriented Programming (OOP) concepts.
It allows users to manage Books, Members, and Loans in a library. The system also uses file handling (fstream) to save data persistently in text files.

✨ Features

Book Management

Add new books with ID, Title, Author, and Number of Copies.

View the list of available books.

Keeps track of total and available copies.

Member Management

Add library members with a unique ID and Name.

View the list of registered members.

Loan Management

Issue a book to a member with a unique Loan ID.

Return books by entering Loan ID.

View all current and past loans with their status (Issued/Returned).

File Storage

Books are stored in books.txt

Members are stored in members.txt

Loans are stored in loans.txt

🛠️ Technologies Used

C++

OOP Concepts

Classes (Book, Member, Loan, Library)

Encapsulation

File Handling (fstream for saving data)

📂 Project Structure
├── main.cpp        # Main source code file
├── books.txt       # Stores book details
├── members.txt     # Stores member details
├── loans.txt       # Stores loan records
└── README.md       # Project documentation

🚀 How to Run

Compile the code:

g++ main.cpp -o library


Run the program:

./library

📋 Menu Options

When you run the program, you will see a menu:

--- Library Management ---
1. Add Book
2. List Books
3. Add Member
4. List Members
5. Issue Book
6. Return Book
7. List Loans
0. Exit


Choose a number to perform an action.

Data will be saved automatically to text files after every change.

📝 Example Usage

Add a book → Book ID: 101, Title: "C++ Basics", Author: "Bjarne Stroustrup", Copies: 3

Add a member → Member ID: 1, Name: "Alice"

Issue a book → Loan ID: 1001, Book ID: 101, Member ID: 1

Return a book → Enter Loan ID: 1001

✅ Key Points

User chooses their own Book IDs, Member IDs, and Loan IDs.

Prevents duplicate IDs.

Tracks book availability correctly.

Saves everything in files for persistence.
