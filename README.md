# Library-Management-System
📚 Library Management System (C++)
A robust, console-based Library Management System built using Object-Oriented Programming (OOP) principles in C++. This project demonstrates the practical application of classes, inheritance, polymorphism, and file handling.

🚀 Features
Book Management: Add, update, delete, and search for books by title, author, or ISBN.

Member Management: Register new library members and track their borrowing history.

Transaction System: Seamlessly handle book check-outs (issuing) and returns.

Data Persistence: Uses file handling to ensure all data is saved between sessions.

Search Functionality: Fast lookup for books and member records.

🛠 OOP Concepts Applied
This project was designed with a focus on clean, modular code:

Encapsulation: Used to protect sensitive data like Member IDs and Book quantities within classes.

Inheritance: Implemented for different user types (e.g., Librarian and Member inheriting from a base User class).
📁 Project Structure
├── src/
│   ├── main.cpp          # Entry point of the application
│   ├── Book.cpp          # Book class implementation
│   ├── Member.cpp        # Member class implementation
│   └── Library.cpp       # Core logic and system controller
├── include/
│   ├── Book.h            # Header for Book class
│   ├── Member.h          # Header for Member class
│   └── Library.h         # Header for Library class
├── data/
│   ├── books.txt         # Persistent book storage
│   └── members.txt       # Persistent member storage
└── README.md
Polymorphism: Utilized virtual functions for specialized display methods.

Abstraction: Used header files (.h) to hide implementation details from the user interface.
