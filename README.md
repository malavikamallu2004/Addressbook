
# Address Book 

## Introduction
The Address Book Management System is a console-based application developed in C that enables users to manage contact information. It provides functionalities to add, search, edit, delete, and organize contacts, with data stored using file handling.

## Key Features
- Add new contact details
- Search for existing contacts
- Modify contact information
- Delete contacts
- View and manage contact records
- Persistent data storage using CSV files

## Implementation
The application is developed using modular programming in C, with separate source and header files for contact management and file operations. Contact details are stored in a CSV file to maintain data across program executions.

## Technologies & Concepts
- C Programming
- Structures
- Pointers
- File Handling
- String Manipulation
- Modular Programming

## Project Files

| File | Purpose |
|---|---|
| `main.c` | Application entry point |
| `contact.c` | Implements contact management operations |
| `contact.h` | Contact function declarations |
| `file.c` | Implements file handling operations |
| `file.h` | File handling declarations |
| `contact.csv` | Contact data storage |

## Build and Run

### Compile
bash
gcc main.c contact.c file.c -o addressbook


### Execute
bash
./addressbook


## Learning Outcomes
- Understanding modular application development in C
- Working with structures and pointers
- Implementing file-based data storage
- Developing menu-driven applications
- Handling and managing structured data

---
Developed as a C programming project.
