# Library Manager

A C++17 console application for managing a small library. Each book stores a unique
ID, title, author and availability state (Available / Issued). Records are kept in
memory for the duration of a session.

- **Student:** HASSAN ALI SHAH (16596)
- **Program:** BS(SE)
- **Course:** CSC-331(L) Software Construction & Development
- **Assignment:** Assignment 1 - Git Workflow and Release Management

## Current version: v1.0.0 (baseline)

Menu options:

```
1. Add book
2. Display all books
0. Exit
```

## Build

Requires a C++17 compiler (g++).

```bash
g++ -std=c++17 -O2 -Wall -Wextra main.cpp -o library.exe
```

## Run

```bash
./library.exe
```

## Project structure

| File | Purpose |
|------|---------|
| `main.cpp` | Console application source |
| `README.md` | Project documentation |
| `CHANGELOG.md` | Version history |
| `.gitignore` | Excludes compiled binaries and build output |

## Roadmap

- `feature/search` - search a book by ID (v1.1.0)
- `feature/issue-return` - issue and return a book (v1.2.0)
- `fix/return-available` - reject returning a book that is already available (v1.2.1)

## Versioning

This project follows Semantic Versioning (MAJOR.MINOR.PATCH):

- MAJOR: incompatible or breaking changes
- MINOR: new backward-compatible features
- PATCH: backward-compatible bug fixes
