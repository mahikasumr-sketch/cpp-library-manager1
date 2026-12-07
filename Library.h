// Library.h
#ifndef LIBRARY_H
#define LIBRARY_H

#include "Book.h"
#include "Loan.h"
#include "Member.h"
#include <string>
#include <vector>

class Library {
private:
    std::vector<Book> books_;
    std::vector<Member> members_;
    std::vector<Loan> loans_;

    std::string booksFile_;
    std::string membersFile_;
    std::string loansFile_;

    Book* findBook(const std::string& bookId);
    const Book* findBook(const std::string& bookId) const;
    const Member* findMember(const std::string& memberId) const;
    Loan* findActiveLoanByBook(const std::string& bookId);

    std::string nextLoanId() const;

public:
    Library(std::string booksFile = "books.csv",
            std::string membersFile = "members.csv",
            std::string loansFile = "loans.csv");

    void loadAll();
    bool saveAll() const;

    bool addBook(const std::string& id, const std::string& title, const std::string& author);
    bool registerMember(const std::string& id, const std::string& name);

    bool issueBook(const std::string& bookId, const std::string& memberId);
    bool returnBook(const std::string& bookId);

    void listBooks() const;
    void listAvailableBooks() const;
    void listMembers() const;
    void listLoans(bool activeOnly = false) const;
    void searchBooks(const std::string& query) const;
};

#endif
