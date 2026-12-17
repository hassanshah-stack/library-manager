# Changelog

All notable changes to this project are documented in this file.
The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/)
and this project adheres to [Semantic Versioning](https://semver.org/).

## [1.2.1] - 2026-12-17

### Fixed

- Returning a book that is already available now prints an explanatory message and leaves its state unchanged instead of reporting a successful return

### Added

- `test_library.py`, a Python regression script covering all menu options

## [1.2.0] - 2026-12-17

### Added

- Issue a book (`issueBook`) through menu option 4; an already issued book is rejected
- Return a book (`returnBook`) through menu option 5
- Resolved the merge conflict between `feature/search` and `feature/issue-return` by keeping both features

## [1.1.0] - 2026-12-17

### Added

- Search a book by ID (`searchBookById`) through menu option 3
- Search shows the book's title, author and availability, or a not-found message

## [1.0.0] - 2026-12-17

### Added

- Baseline Library Manager console application (`main.cpp`)
- Add a book with ID, title and author; duplicate IDs are rejected
- Display all books with their availability status
- `.gitignore` excluding compiled binaries and build output
- Project `README.md`
