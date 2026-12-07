// Member.h
#ifndef MEMBER_H
#define MEMBER_H

#include <string>

class Member {
private:
    std::string id_;
    std::string name_;

public:
    Member(std::string id, std::string name);

    const std::string& getId() const;
    const std::string& getName() const;

    std::string toCsv() const;
    static bool fromCsv(const std::string& line, Member& outMember);
    void printSummary() const;
};

#endif
