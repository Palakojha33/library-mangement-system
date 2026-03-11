# Library Management System (C - Terminal)

Simple terminal-based Library Management System using C (data structures & file handling).

## Features
- Add book
- Display all books
- Search book by ID
- Update book
- Delete book
- Issue book (decrease copies)
- Return book (increase copies)
- Data persisted in `books.dat` (binary file)

## Build & Run (Linux / macOS / WSL)
1. Open terminal in project folder.
2. Compile:
```
gcc -o library main.c library.c
```
3. Run:
```
./library
```

On Windows (MinGW), replace `gcc` with your compiler and run `library.exe`.

