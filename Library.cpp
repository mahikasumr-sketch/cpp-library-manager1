// Library.cpp
#include "Library.h"
#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>
#include <utility>

namespace {
std::string toLower(std::string s) {
    for (char& ch : s) {
        ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
    }
    return s;
}
} // namespace

Library::Library(std::string booksFile, std::string membersFile, std::string loansFile)
    : booksFile_(std::move(booksFile)),
      membersFile_(std::move(membersFile)),
      loansFile_(std::move(loansFile)) {}

Book* Library::findBook(const std::string& bookId) {
    for (Book& b : books_) {
        if (b.getId() == bookId) return &b;
    }
    return nullptr;
}

const Book* Library::findBook(const std::string& bookId) const {
    for (const Book& b : books_) {
        if (b.getId() == bookId) return &b;
    }
    return nullptr;
}

const Member* Library::findMember(const std::string& memberId) const {
    for (const Member& m : members_) {
        if (m.getId() == memberId) return &m;
    }
    return nullptr;
}

Loan* Library::findActiveLoanByBook(const std::string& bookId) {
    for (Loan& l : loans_) {
        if (l.getBookId() == bookId && !l.isReturned()) {
            return &l;
        }
    }
    return nullptr;
}

std::string Library::nextLoanId() const {
    int num = static_cast<int>(loans_.size()) + 1;
    std::string digits = std::to_string(num);
    while (digits.size() < 3) digits = "0" + digits;
    return "L" + digits;
}

void Library::loadAll() {
    books_.clear();
    members_.clear();
    loans_.clear();

    std::ifstream bIn(booksFile_);
    std::string line;
    while (std::getline(bIn, line)) {
        if (line.empty() || line.rfind("id|", 0) == 0) continue;
        Book b("", "", "");
        if (Book::fromCsv(line, b)) books_.push_back(b);
    }

    std::ifstream mIn(membersFile_);
    while (std::getline(mIn, line)) {
        if (line.empty() || line.rfind("id|", 0) == 0) continue;
        Member m("", "");
        if (Member::fromCsv(line, m)) members_.push_back(m);
    }

    std::ifstream lIn(loansFile_);
    while (std::getline(lIn, line)) {
        if (line.empty() || line.rfind("loan_id|", 0) == 0) continue;
        Loan l("", "", "");
        if (Loan::fromCsv(line, l)) loans_.push_back(l);
    }
}

bool Library::saveAll() const {
    std::ofstream bOut(booksFile_);
    if (!bOut) return false;
    bOut << "id|title|author|available\n";
    for (const Book& b : books_) bOut << b.toCsv() << "\n";

    std::ofstream mOut(membersFile_);
    if (!mOut) return false;
    mOut << "id|name\n";
    for (const Member& m : members_) mOut << m.toCsv() << "\n";

    std::ofstream lOut(loansFile_);
    if (!lOut) return false;
    lOut << "loan_id|book_id|member_id|returned\n";
    for (const Loan& l : loans_) lOut << l.toCsv() << "\n";

    return true;
}

bool Library::addBook(const std::string& id, const std::string& title, const std::string& author) {
    if (id.empty() || title.empty() || author.empty()) return false;
    if (findBook(id) != nullptr) return false;
    books_.emplace_back(id, title, author, true);
    return true;
}

bool Library::registerMember(const std::string& id, const std::string& name) {
    if (id.empty() || name.empty()) return false;
    if (findMember(id) != nullptr) return false;
    members_.emplace_back(id, name);
    return true;
}

bool Library::issueBook(const std::string& bookId, const std::string& memberId) {
    Book* book = findBook(bookId);
    if (!book) {
        std::cout << "Book not found.\n";
        return false;
    }
    if (!book->isAvailable()) {
        std::cout << "Book is currently issued.\n";
        return false;
    }
    if (!findMember(memberId)) {
        std::cout << "Member not found.\n";
        return false;
    }

    book->setAvailable(false);
    loans_.emplace_back(nextLoanId(), bookId, memberId, false);
    return true;
}

bool Library::returnBook(const std::string& bookId) {
    Book* book = findBook(bookId);
    if (!book) {
        std::cout << "Book not found.\n";
        return false;
    }
    Loan* activeLoan = findActiveLoanByBook(bookId);
    if (!activeLoan || book->isAvailable()) {
        std::cout << "No active loan found for this book.\n";
        return false;
    }

    activeLoan->markReturned();
    book->setAvailable(true);
    return true;
}

void Library::listBooks() const {
    if (books_.empty()) {
        std::cout << "No books in catalog.\n";
        return;
    }
    for (const Book& b : books_) b.printSummary();
}

void Library::listAvailableBooks() const {
    bool any = false;
    for (const Book& b : books_) {
        if (b.isAvailable()) {
            b.printSummary();
            any = true;
        }
    }
    if (!any) std::cout << "No available books right now.\n";
}

void Library::listMembers() const {
    if (members_.empty()) {
        std::cout << "No registered members.\n";
        return;
    }
    for (const Member& m : members_) m.printSummary();
}

void Library::listLoans(bool activeOnly) const {
    bool any = false;
    for (const Loan& l : loans_) {
        if (activeOnly && l.isReturned()) continue;
        l.printSummary();
        any = true;
    }
    if (!any) {
        std::cout << (activeOnly ? "No active loans.\n" : "No loan records found.\n");
    }
}

void Library::searchBooks(const std::string& query) const {
    std::string needle = toLower(query);
    bool any = false;
    for (const Book& b : books_) {
        if (toLower(b.getId()).find(needle) != std::string::npos ||
            toLower(b.getTitle()).find(needle) != std::string::npos ||
            toLower(b.getAuthor()).find(needle) != std::string::npos) {
            b.printSummary();
            any = true;
        }
    }
    if (!any) std::cout << "No matching books found.\n";
}
