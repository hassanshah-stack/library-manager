#include <iostream>
#include <limits>
#include <string>
#include <vector>

struct Book {
    int id;
    std::string title;
    std::string author;
    bool available;
};

void addBook(std::vector<Book>& books) {
    int id;
    std::cout << "Enter book ID: ";
    std::cin >> id;

    for (const Book& book : books) {
        if (book.id == id) {
            std::cout << "A book with ID " << id << " already exists.\n";
            return;
        }
    }

    std::string title;
    std::string author;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cout << "Enter title: ";
    std::getline(std::cin, title);
    std::cout << "Enter author: ";
    std::getline(std::cin, author);

    books.push_back({id, title, author, true});
    std::cout << "Book added successfully.\n";
}

void displayBooks(const std::vector<Book>& books) {
    if (books.empty()) {
        std::cout << "No books in the library.\n";
        return;
    }

    std::cout << "ID | Title | Author | Status\n";
    std::cout << "----------------------------------------\n";
    for (const Book& book : books) {
        std::cout << book.id << " | " << book.title << " | " << book.author << " | "
                  << (book.available ? "Available" : "Issued") << "\n";
    }
}

int searchBookById(const std::vector<Book>& books, int id) {
    for (std::size_t i = 0; i < books.size(); ++i) {
        if (books[i].id == id) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

bool issueBook(std::vector<Book>& books, int id) {
    for (Book& book : books) {
        if (book.id == id) {
            if (!book.available) {
                std::cout << "Book with ID " << id << " is already issued.\n";
                return false;
            }
            book.available = false;
            std::cout << "Book with ID " << id << " issued successfully.\n";
            return true;
        }
    }
    std::cout << "Book with ID " << id << " not found.\n";
    return false;
}

bool returnBook(std::vector<Book>& books, int id) {
    for (Book& book : books) {
        if (book.id == id) {
            if (book.available) {
                std::cout << "Book with ID " << id
                          << " is already available; nothing to return.\n";
                return false;
            }
            book.available = true;
            std::cout << "Book with ID " << id << " returned successfully.\n";
            return true;
        }
    }
    std::cout << "Book with ID " << id << " not found.\n";
    return false;
}

int main() {
    std::vector<Book> books;
    int choice = -1;

    while (true) {
        std::cout << "\n===== Library Manager =====\n";
        std::cout << "1. Add book\n";
        std::cout << "2. Display all books\n";
        std::cout << "3. Search book by ID\n";
        std::cout << "4. Issue book\n";
        std::cout << "5. Return book\n";
        std::cout << "0. Exit\n";
        std::cout << "Enter your choice: ";

        if (!(std::cin >> choice)) {
            std::cout << "\nInvalid input. Exiting.\n";
            return 1;
        }

        switch (choice) {
            case 1:
                addBook(books);
                break;
            case 2:
                displayBooks(books);
                break;
            case 3: {
                int id;
                std::cout << "Enter book ID to search: ";
                std::cin >> id;
                int index = searchBookById(books, id);
                if (index == -1) {
                    std::cout << "Book with ID " << id << " not found.\n";
                } else {
                    const Book& book = books[static_cast<std::size_t>(index)];
                    std::cout << "Book found: ID " << book.id << " | " << book.title << " | "
                              << book.author << " | "
                              << (book.available ? "Available" : "Issued") << "\n";
                }
                break;
            }
            case 4: {
                int id;
                std::cout << "Enter book ID to issue: ";
                std::cin >> id;
                issueBook(books, id);
                break;
            }
            case 5: {
                int id;
                std::cout << "Enter book ID to return: ";
                std::cin >> id;
                returnBook(books, id);
                break;
            }
            case 0:
                std::cout << "Goodbye!\n";
                return 0;
            default:
                std::cout << "Invalid choice. Please try again.\n";
                break;
        }
    }
}
