// main.cpp
#include "Library.h"
#include <iostream>
#include <limits>
#include <string>

namespace {
int readIntInRange(const std::string& prompt, int minVal, int maxVal) {
    while (true) {
        std::cout << prompt;
        int choice;
        if (std::cin >> choice && choice >= minVal && choice <= maxVal) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return choice;
        }
        std::cout << "Invalid input. Enter a number between " << minVal << " and " << maxVal << ".\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

std::string readNonEmptyLine(const std::string& prompt) {
    while (true) {
        std::cout << prompt;
        std::string line;
        std::getline(std::cin, line);
        if (!line.empty()) return line;
        std::cout << "Input cannot be empty.\n";
    }
}
} // namespace

int main() {
    Library library;
    library.loadAll();

    while (true) {
        std::cout << "\n=== Object-Oriented Library Manager ===\n"
                  << "1. Add Book\n"
                  << "2. Register Member\n"
                  << "3. Issue Book\n"
                  << "4. Return Book\n"
                  << "5. Search Books\n"
                  << "6. List All Books\n"
                  << "7. List Available Books\n"
                  << "8. List Members\n"
                  << "9. List Active Loans\n"
                  << "10. Save & Exit\n";

        int choice = readIntInRange("Select an option (1-10): ", 1, 10);

        if (choice == 1) {
            std::string id = readNonEmptyLine("Book ID: ");
            std::string title = readNonEmptyLine("Title: ");
            std::string author = readNonEmptyLine("Author: ");
            if (library.addBook(id, title, author)) {
                library.saveAll();
                std::cout << "Book added and saved.\n";
            } else {
                std::cout << "Could not add book (duplicate ID or empty field).\n";
            }
        } else if (choice == 2) {
            std::string id = readNonEmptyLine("Member ID: ");
            std::string name = readNonEmptyLine("Member Name: ");
            if (library.registerMember(id, name)) {
                library.saveAll();
                std::cout << "Member registered and saved.\n";
            } else {
                std::cout << "Could not register member (duplicate ID or empty field).\n";
            }
        } else if (choice == 3) {
            std::string bookId = readNonEmptyLine("Book ID to issue: ");
            std::string memberId = readNonEmptyLine("Member ID: ");
            if (library.issueBook(bookId, memberId)) {
                library.saveAll();
                std::cout << "Book issued and saved.\n";
            }
        } else if (choice == 4) {
            std::string bookId = readNonEmptyLine("Book ID to return: ");
            if (library.returnBook(bookId)) {
                library.saveAll();
                std::cout << "Book returned and saved.\n";
            }
        } else if (choice == 5) {
            std::string query = readNonEmptyLine("Search keyword (ID, title, or author): ");
            library.searchBooks(query);
        } else if (choice == 6) {
            library.listBooks();
        } else if (choice == 7) {
            library.listAvailableBooks();
        } else if (choice == 8) {
            library.listMembers();
        } else if (choice == 9) {
            library.listLoans(true);
        } else if (choice == 10) {
            if (library.saveAll()) {
                std::cout << "Data saved. Goodbye!\n";
            } else {
                std::cout << "Warning: failed to save data.\n";
            }
            break;
        }
    }

    return 0;
}
