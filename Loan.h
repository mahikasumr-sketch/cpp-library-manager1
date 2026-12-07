// Loan.h
#ifndef LOAN_H
#define LOAN_H

#include <string>

class Loan {
private:
    std::string loanId_;
    std::string bookId_;
    std::string memberId_;
    bool returned_;

public:
    Loan(std::string loanId, std::string bookId, std::string memberId, bool returned = false);

    const std::string& getLoanId() const;
    const std::string& getBookId() const;
    const std::string& getMemberId() const;
    bool isReturned() const;

    void markReturned();

    std::string toCsv() const;
    static bool fromCsv(const std::string& line, Loan& outLoan);
    void printSummary() const;
};

#endif
