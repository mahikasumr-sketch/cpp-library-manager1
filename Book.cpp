// Book.cpp
#include "Book.h"
#include <iostream>
#include <sstream>
#include <utility>

Book::Book(std::string id, std::string title, std::string author, bool available)
    : id_(std::move(id)), title_(std::move(title)), author_(std::move(author)), available_(available) {}

const std::string& Book::getId() const { return id_; }
const std::string& Book::getTitle() const { return title_; }
const std::string& Book::getAuthor() const { return author_; }
bool Book::isAvailable() const { return available_; }

void Book::setAvailable(bool available) { available_ = available; }

std::string Book::toCsv() const {
    return id_ + "|" + title_ + "|" + author_ + "|" + (available_ ? "1" : "0");
}

bool Book::fromCsv(const std::string& line, Book& outBook) {
    if (line.empty()) return false;
    std::stringstream ss(line);
    std::string id, title, author, availStr;

    if (!std::getline(ss, id, '|')) return false;
    if (!std::getline(ss, title, '|')) return false;
    if (!std::getline(ss, author, '|')) return false;
    if (!std::getline(ss, availStr)) return false;

    if (id.empty() || title.empty() || author.empty()) return false;
    bool avail = (availStr == "1" || availStr == "true");
    outBook = Book(id, title, author, avail);
    return true;
}

void Book::printSummary() const {
    std::cout << "[" << id_ << "] " << title_ << " — " << author_
              << " | Status: " << (available_ ? "Available" : "Issued") << "\n";
}
