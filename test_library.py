#!/usr/bin/env python3
"""Regression tests for Library Manager.

Feeds a fixed scripted session to the compiled binary and checks the console
output for every menu option. Exits with status 0 only if all 14 checks pass.

Usage:
    python test_library.py [path-to-binary]
"""

import os
import subprocess
import sys

SCRIPTED_SESSION = """1
101
Clean Code
Robert Martin
1
101
Duplicate Title
Some Author
1
102
The Pragmatic Programmer
Andrew Hunt
2
3
101
3
999
4
101
4
101
2
5
101
5
101
5
999
9
2
0
"""


def find_binary():
    for name in ("library.exe", "library"):
        if os.path.isfile(name):
            return os.path.abspath(name)
    return None


def run_session(binary):
    result = subprocess.run(
        [binary],
        input=SCRIPTED_SESSION,
        capture_output=True,
        text=True,
        timeout=30,
    )
    return result.returncode, result.stdout


def build_checks(output, returncode):
    return [
        ("add book accepts two new books", output.count("Book added successfully.") == 2),
        ("add book rejects duplicate ID", "A book with ID 101 already exists." in output),
        (
            "display books shows available titles",
            "101 | Clean Code | Robert Martin | Available" in output
            and "102 | The Pragmatic Programmer | Andrew Hunt | Available" in output,
        ),
        (
            "search finds an existing book by ID",
            "Book found: ID 101 | Clean Code | Robert Martin | Available" in output,
        ),
        (
            "search reports an unknown ID",
            "Enter book ID to search: Book with ID 999 not found." in output,
        ),
        (
            "issue marks a book as issued",
            "Enter book ID to issue: Book with ID 101 issued successfully." in output,
        ),
        (
            "issue rejects an already issued book",
            "Enter book ID to issue: Book with ID 101 is already issued." in output,
        ),
        (
            "display shows issued status",
            "101 | Clean Code | Robert Martin | Issued" in output
            and "102 | The Pragmatic Programmer | Andrew Hunt | Available" in output,
        ),
        (
            "return marks a book as available",
            "Enter book ID to return: Book with ID 101 returned successfully." in output,
        ),
        (
            "return rejects an already available book",
            "Enter book ID to return: Book with ID 101 is already available; nothing to return."
            in output,
        ),
        (
            "return reports an unknown ID",
            "Enter book ID to return: Book with ID 999 not found." in output,
        ),
        ("invalid menu option is rejected", output.count("Invalid choice. Please try again.") == 1),
        (
            "display after return shows book available again",
            output.count("101 | Clean Code | Robert Martin | Available") >= 2,
        ),
        ("exit option terminates cleanly", "Goodbye!" in output and returncode == 0),
    ]


def main():
    binary = sys.argv[1] if len(sys.argv) > 1 else find_binary()
    if not binary or not os.path.isfile(binary):
        print("FAIL: could not find the compiled binary (library.exe or library)")
        return 2

    returncode, output = run_session(binary)
    checks = build_checks(output, returncode)

    passed = 0
    for name, ok in checks:
        print(f"[{'PASS' if ok else 'FAIL'}] {name}")
        passed += 1 if ok else 0

    print(f"\n{passed}/{len(checks)} checks passed")
    return 0 if passed == len(checks) else 1


if __name__ == "__main__":
    sys.exit(main())
