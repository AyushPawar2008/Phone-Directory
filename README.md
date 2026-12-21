# Phone Directory Management System

## Project Overview

The Phone Directory Management System is a C-based application that helps users manage contacts and maintain call history. It uses MySQL for permanent data storage and different data structures for efficient contact management.

## Team Members

- Ayush Pawar
- Varun Thakur
- Yuvraj Beloshe
- Pratik Kaduskar
- Aayush Dhumal
- Aditya Hindurao

## Features

- Add new contacts.
- Search contacts by name.
- Search contacts by phone number.
- Update contact phone number and email.
- Delete contacts.
- Undo the last deleted contact.
- Display all contacts alphabetically.
- Make calls and maintain call history.
- Display call history in newest-first and oldest-first order.
- Display most-called contacts based on call count.

## Data Structures and Algorithms Used

### 1. Binary Search Tree (BST)
Used to store and manage contacts alphabetically by name. It supports insertion, searching, deletion and inorder traversal.

### 2. Stack
Used to store deleted contacts and restore the most recently deleted contact using the Undo operation.

### 3. Doubly Linked List
Used to maintain call history and display records in both newest-first and oldest-first order.

### 4. Array and Bubble Sort
Used to collect contacts from the BST and sort them according to call count in descending order.

## Database Tables

The project uses MySQL with the following tables:

### Contacts Table
Stores contact ID, name, phone number, email and call count.

### Call Log Table
Stores call ID, contact name and call date and time.

## Technologies Used

- C Programming
- MySQL
- MySQL Workbench
- Visual Studio Code
- Git and GitHub

## Project File Structure


## Project File Structure

```text
Phone-Directory/
│
├── main.c
├── db.c
├── database.sql
├── bst.c
├── stack.c
├── call_log.c
├── sorting.c
├── README.md
└── screenshots/
    ├── main-menu.png
    ├── add-search.png
    ├── update-delete-undo.png
    ├── call-log.png
    ├── most-called.png
    └── database.png
```


## How to Run the Project

### Step 1: Clone the Repository

git clone https://github.com/AyushPawar2008/Phone-Directory.git

### Step 2: Open the Project Folder

cd Phone-Directory

### Step 3: Set Up the Database

Execute the database.sql file in MySQL Workbench to create the database, tables and MySQL user.

### Step 4: Compile the Program

gcc main.c -o phone.exe -I"C:\Program Files\MySQL\MySQL Server 26.10\include" -L"C:\Program Files\MySQL\MySQL Server 26.10\lib" -l:libmysql.lib


### Step 5: Run the Program

.\phone.exe

## Testing

The project is tested for:

- Adding and searching contacts.
- Updating contact details.
- Deleting and undoing contacts.
- Displaying contacts alphabetically.
- Maintaining call history.
- Displaying most-called contacts.
- MySQL database connectivity and data storage.

## Output Screenshots

### 1. Main Menu
![Main Menu](<screenshots/Main Menu.jpeg>)

### 2. Add and Search Contact
![Add and Search Contact](<screenshots/ADD and Search Contact.jpeg>)

### 3. Update, Delete and Undo Contact
![Update Delete and Undo](<screenshots/Delete a contact.jpeg>)

### 4. Call Log
![Call Log](<screenshots/Call log.jpeg>)

### 5. Most Called Contacts
![Most Called Contacts](<screenshots/Most called Contacts.jpeg>)

### 6. MySQL Database
![MySQL Database](<screenshots/MYSQL Databse.jpeg>)

## Conclusion

The Phone Directory Management System demonstrates the practical implementation of data structures and algorithms using C programming and MySQL. It provides an organized way to manage contacts, maintain call history and perform different contact operations.

