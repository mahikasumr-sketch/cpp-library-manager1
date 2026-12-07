// Loan.cpp
#include "Loan.h"
#include <iostream>
#include <sstream>
#include <utility>

Loan::Loan(std::string loanId, std::string bookId, std::string memberId, bool returned)
    : loanId_(std::move(loanId)),
      bookId_(std::move(bookId)),
      memberId_(std::move(memberId)),
      returned_(returned) {}

const std::string& Loan::getLoanId() const { return loanId_; }
const std::string& Loan::getBookId() const { return bookId_; }
const std::string& Loan::getMemberId() const { return memberId_; }
bool Loan::isReturned() const { return returned_; }

void Loan::markReturned() { returned_ = true; }

std::string Loan::toCsv() const {
    return loanId_ + "|" + bookId_ + "|" + memberId_ + "|" + (returned_ ? "1" : "0");
}

bool Loan::fromCsv(const std::string& line, Loan& outLoan) {
    if (line.empty()) return false;
    std::stringstream ss(line);
    std::string loanId, bookId, memberId, retStr;

    if (!std::getline(ss, loanId, '|')) return false;
    if (!std::getline(ss, bookId, '|')) return false;
    if (!std::getline(ss, memberId, '|')) return false;
    if (!std::getline(ss, retStr)) return false;

    if (loanId.empty() || bookId.empty() || memberId.empty()) return false;
    bool returned = (retStr == "1" || retStr == "true");
    outLoan = Loan(loanId, bookId, memberId, returned);
    return true;
}

void Loan::printSummary() const {
    std::cout << "Loan [" << loanId_ << "] Book: " << bookId_
              << " | Member: " << memberId_
              << " | Status: " << (returned_ ? "Returned" : "Active") << "\n";
}
