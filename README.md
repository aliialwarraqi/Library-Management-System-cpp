# Library Management System (C++)

A console-based library management system built in C++. Manages books and members, handles borrowing/returning, and calculates overdue fines automatically. Data persists between runs using simple file storage.

## Features

- Add books and members
- Search for a book and check availability
- Borrow and return books
- Automatic overdue fine calculation (tiered rate — the longer it's late, the higher the daily rate)
- Data is saved to text files and reloaded automatically on the next run

## How it works

- **Add Book / Add Member** — takes input from the admin and stores it in memory
- **Search Book** — looks up a book by title (or partial title) and shows how many copies are available
- **Borrow Book** — reduces the available copy count
- **Return Book** — increases the available copy count and calculates a fine if the book was kept longer than the allowed period:
  - 0 days late → no fine
  - 1–7 days late → 5 EGP per day late
  - More than 7 days late → 10 EGP per day late
- **Save/Load** — all data is written to `books.txt` and `members.txt` in a simple format, and reloaded automatically the next time the program starts

## Tech

- C++ (standard library only — `iostream`, `vector`, `string`, `fstream`)
- No external dependencies

## Running it

Compile with any C++ compiler, for example:

```
g++ -o library_system library_simple.cpp
./library_system
```

Or open it directly in Visual Studio and run.

## What I learned

Built this as a personal project to practice structuring a program around structs, functions, and simple file persistence, as well as designing a small tiered-logic system (the fine calculation) rather than a single flat rule.
