# cpp-library-manager1
# Object-Oriented Library Manager (C++)

A multi-file C++17 CLI library management system using classes, encapsulation, `std::vector` collections, input validation, and file persistence.

## Class Diagram

```mermaid
classDiagram
    class Book {
        -string id_
        -string title_
        -string author_
        -bool available_
        +getId() string
        +getTitle() string
        +getAuthor() string
        +isAvailable() bool
        +setAvailable(bool) void
        +toCsv() string
        +fromCsv(string, Book)$ bool
        +printSummary() void
    }

    class Member {
        -string id_
        -string name_
        +getId() string
        +getName() string
        +toCsv() string
        +fromCsv(string, Member)$ bool
        +printSummary() void
    }

    class Loan {
        -string loanId_
        -string bookId_
        -string memberId_
        -bool returned_
        +getLoanId() string
        +getBookId() string
        +getMemberId() string
        +isReturned() bool
        +markReturned() void
        +toCsv() string
        +fromCsv(string, Loan)$ bool
        +printSummary() void
    }

    class Library {
        -vector~Book~ books_
        -vector~Member~ members_
        -vector~Loan~ loans_
        +loadAll() void
        +saveAll() bool
        +addBook(id, title, author) bool
        +registerMember(id, name) bool
        +issueBook(bookId, memberId) bool
        +returnBook(bookId) bool
        +searchBooks(query) void
        +listBooks() void
        +listAvailableBooks() void
        +listMembers() void
        +listLoans(activeOnly) void
    }

    Library "1" *-- "*" Book
    Library "1" *-- "*" Member
    Library "1" *-- "*" Loan
```

## Build & Run

```bash
g++ -std=c++17 -Wall -Wextra *.cpp -o library_manager
./library_manager
```

## Execution Output Screenshots
## Execution Output Screenshots
<img width="1014" height="768" alt="Screenshot 2026-12-07 161458" src="https://github.com/user-attachments/assets/e7cbb776-cb54-4103-b34d-6ed9c6f75156" />
<img width="970" height="724" alt="Screenshot 2026-12-07 161508" src="https://github.com/user-attachments/assets/83c470d0-9886-4724-a46d-05915028123a" />
<img width="1312" height="1304" alt="Screenshot 2026-12-07 161519" src="https://github.com/user-attachments/assets/dc3ace8a-8aee-4ad5-9e1e-c98f865fef71" />



