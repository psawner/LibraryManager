# Library Management System

A simple yet feature-rich **C++ Book Management System** designed to simulate how a library manages books and users.  
The system supports both **admin** and **reader** roles, allowing secure book issuance, return, addition, and removal.

## Features

### Admin Functionalities
- Add new books to the library  
- Remove books from the system  
- View all users and their borrowed books  
- View all books with availability status  

### User Functionalities
- Borrow and return books  
- Search books by title and author  
- Maintain a personal record of borrowed books  
- Automatically updates the book’s availability status  


## Core Concepts Used
- **OOP (Classes & Objects)**  
- **Encapsulation & Data Abstraction**  
- **File Handling (Data Persistence)**  
- **Vectors and Iterators**  
- **Case-insensitive Search**  
- **ANSI Colors & Table Formatting** for a clean console UI  

---

## Project Structure

```bash
BookManagementSystem/
│
├── bookProject.cpp     # Main source code file containing all logic
├── books.txt           # Stores all book data (Book ID, title, author, status)
├── users.txt           # Stores user data and borrowed book info
└── README.md           # Project documentation

