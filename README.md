# Library Manager

A C++17 console application for managing a small library. Each book stores a unique
ID, title, author and availability state (Available / Issued). Records are kept in
memory for the duration of a session.

- **Student:** HASSAN ALI SHAH (16596)
- **Program:** BS(SE)
- **Course:** CSC-331(L) Software Construction & Development
- **Assignment:** Assignment 1 - Git Workflow and Release Management

## Features

| Version | Feature | Branch |
|---------|---------|--------|
| v1.0.0 | Add book, display all books | `main` (baseline) |
| v1.1.0 | Search book by ID | `feature/search` |
| v1.2.0 | Issue and return a book | `feature/issue-return` |
| v1.2.1 | Fix: returning an already available book is rejected | `fix/return-available` |

Menu options:

```
1. Add book
2. Display all books
3. Search book by ID
4. Issue book
5. Return book
0. Exit
```

## Build

Requires a C++17 compiler (g++).

Windows:

```bash
g++ -std=c++17 -O2 -Wall -Wextra main.cpp -o library.exe
```

Linux/macOS:

```bash
g++ -std=c++17 -O2 -Wall -Wextra main.cpp -o library
```

## Run

```bash
./library.exe
```

## Sample session

```
===== Library Manager =====
1. Add book
2. Display all books
3. Search book by ID
4. Issue book
5. Return book
0. Exit
Enter your choice: 1
Enter book ID: 101
Enter title: Clean Code
Enter author: Robert Martin
Book added successfully.
```

## Testing

`test_library.py` feeds a scripted session to the compiled binary and verifies
every menu option, including duplicate IDs, unknown IDs, repeated issue attempts
and returning a book that is already available.

```bash
python test_library.py
```

## Project structure

| File | Purpose |
|------|---------|
| `main.cpp` | Console application source |
| `README.md` | Project documentation |
| `CHANGELOG.md` | Version history |
| `test_library.py` | Regression test script |
| `.gitignore` | Excludes compiled binaries and build output |

## Git workflow

| Branch | Purpose |
|--------|---------|
| `main` | Stable integration branch; every release is merged and tagged here |
| `feature/search` | Implements `searchBookById` and menu option 3 (v1.1.0) |
| `feature/issue-return` | Implements `issueBook` and `returnBook` plus menu options 4 and 5 (v1.2.0). Branched from v1.0.0, so merging it into `main` produced a real merge conflict in `main.cpp` (menu text, option dispatch and the new functions) which was resolved by combining both feature sets |
| `fix/return-available` | Rejects returning a book that is already available and adds `test_library.py` (v1.2.1) |

Releases are marked with annotated tags: `v1.0.0`, `v1.1.0`, `v1.2.0`, `v1.2.1`.
The Windows release package (`library.exe`, `README.txt`, `CHANGELOG.md`) is
attached to the GitHub Release for `v1.2.1`.

## Versioning

This project follows Semantic Versioning (MAJOR.MINOR.PATCH):

- MAJOR: incompatible or breaking changes (none yet, still `0.x`/`1.x` baseline line)
- MINOR: new backward-compatible features (`1.1.0` search, `1.2.0` issue/return)
- PATCH: backward-compatible bug fixes (`1.2.1` return-available fix)

## Reflection

**Why separate branches?** Each feature was developed in isolation so that the
`main` branch always stayed in a releasable state. `feature/search` could be
implemented, reviewed and merged without blocking or destabilising the
issue/return work, and each feature maps cleanly to a version bump.

**What did the conflict teach me?** Because `feature/issue-return` was branched
from the baseline while `feature/search` had already changed the same menu and
function area, Git could not merge automatically. Reading the conflict markers
showed exactly which side contributed what; resolving it meant keeping both
features (all functions, all menu options and all dispatch cases) rather than
picking one side, then re-running the regression tests on the merged result.

**What does each version number mean?** MAJOR changes when the program breaks
compatibility, MINOR adds backward-compatible features (`v1.1.0` added search,
`v1.2.0` added issue/return), and PATCH fixes bugs without changing behaviour
contracts (`v1.2.1` stops an already available book from being "returned").
