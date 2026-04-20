# 📚 Book Library — C Console Application

A simple library management system written in **C**, running in the terminal. It lets you manage books and members, issue and return books, and track late fines — all from a clean menu interface.

---

## 🖥️ Preview

```
====  B O O K   L I B R A R Y  ====

+-------------------------------------+
|                                     |
|   [1]  INTRODUCTION                 |
|   [2]  ADD NEW BOOK                 |
|   [3]  ADD NEW MEMBER               |
|   [4]  ISSUE BOOK                   |
|   [5]  RETURN BOOK                  |
|   [6]  LIST OF BOOKS                |
|   [7]  LIST OF MEMBERS              |
|   [8]  EDIT                         |
|   [0]  QUIT                         |
|                                     |
+-------------------------------------+
```

---

## ✨ Features

- **Add Books** — store title, author, price, and number of copies
- **Add Members** — register members with name, address, and phone
- **Issue Book** — assign a book to a member for a set number of days
- **Return Book** — return a book and automatically calculate late fine (2 Dh/day)
- **List Books** — display all books in a formatted aligned table
- **List Members** — display all members with their fine totals
- **Edit Menu** — modify or delete any book or member
- **Input Validation** — rejects empty input, letters in number fields, and duplicate book codes

---

## 🏗️ Project Structure

```
library.c       # entire project in a single file
README.md       # this file
```

### Data structures

| Struct | Fields |
|--------|--------|
| `book` | code, name, author, price, copies, issued status, issued to, return date |
| `member` | name, address, phone, books taken, total fine |

Both are stored in global arrays (`bo[1000]`, `me[1000]`) and managed in memory during the session.

---

## ⚙️ How to Compile & Run

> **Windows only** — the project uses `<conio.h>` (`getch`, `system("cls")`) which is Windows-specific.

### Using GCC (MinGW / Code::Blocks / Dev-C++)

```bash
gcc library.c -o library.exe
./library.exe
```

### Using MSVC

```bash
cl library.c
library.exe
```

---

## 📋 Requirements

- Windows OS
- GCC (MinGW) or any C compiler that supports `<conio.h>`
- C99 or later (`-std=c99` flag if needed)

---

## 📌 Rules & Logic

- One member can hold **at most 1 book** at a time
- Late fine is **2 Dh per day** past the allowed return date
- Book codes must be **unique positive integers**
- Names must contain **at least one letter**
- Data is stored **in memory only** — it resets when the program closes (no file saving)

---

## 👤 Author

Made by **Ilyass Ahbchane**  
📍 Kenitra, Morocco  
🎓 First-year student in **MIAGE** (Méthodes Informatiques Appliquées à la Gestion des Entreprises)

---

## 🎯 About This Project

This is my **end-of-first-year project**, built entirely from scratch in **C** as part of my MIAGE studies. It was one of my first real programming projects, and I built every part of it myself — from the menu system to the input validation to the table alignment.

Through this project I learned:
- How to work with **structs and arrays** in C
- How to handle **user input safely** (validation, buffer flushing)
- How to build a clean **console UI** with aligned tables and dynamic boxes
- How to implement a full **CRUD system** (Create, Read, Update, Delete)
- How to think about **data relationships** (books linked to members, fine calculation)

It's a simple project by today's standards, but it represents where I started — and I'm proud of it. 🚀

---

## 📄 License

This project is open source and free to use for educational purposes.
