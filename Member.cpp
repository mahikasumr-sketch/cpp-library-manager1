// Member.cpp
#include "Member.h"
#include <iostream>
#include <sstream>
#include <utility>

Member::Member(std::string id, std::string name)
    : id_(std::move(id)), name_(std::move(name)) {}

const std::string& Member::getId() const { return id_; }
const std::string& Member::getName() const { return name_; }

std::string Member::toCsv() const {
    return id_ + "|" + name_;
}

bool Member::fromCsv(const std::string& line, Member& outMember) {
    if (line.empty()) return false;
    std::stringstream ss(line);
    std::string id, name;

    if (!std::getline(ss, id, '|')) return false;
    if (!std::getline(ss, name)) return false;
    if (id.empty() || name.empty()) return false;

    outMember = Member(id, name);
    return true;
}

void Member::printSummary() const {
    std::cout << "[" << id_ << "] " << name_ << "\n";
}
