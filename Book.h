// Book.h
#ifndef BOOK_H
#define BOOK_H

#include <string>

class Book {
private:
    std::string id_;
    std::string title_;
    std::string author_;
    bool available_;

public:
    Book(std::string id, std::string title, std::string author, bool available = true);

    const std::string& getId() const;
    const std::string& getTitle() const;
    const std::string& getAuthor() const;
    bool isAvailable() const;

    void setAvailable(bool available);

    std::string toCsv() const;
    static bool fromCsv(const std::string& line, Book& outBook);
    void printSummary() const;
};

#endif
