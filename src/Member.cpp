#include "Member.h"
#include <algorithm>
#include <sstream>

Member::Member(int id, std::string name, std::string email)
    : id_(id), name_(std::move(name)), email_(std::move(email)) {}

void Member::borrowBook(int bookId) {
    if (!hasBorrowed(bookId)) {
        borrowedBooks_.push_back(bookId);
    }
}

bool Member::returnBook(int bookId) {
    auto it = std::find(borrowedBooks_.begin(), borrowedBooks_.end(), bookId);
    if (it != borrowedBooks_.end()) {
        borrowedBooks_.erase(it);
        return true;
    }
    return false;
}

bool Member::hasBorrowed(int bookId) const {
    return std::find(borrowedBooks_.begin(), borrowedBooks_.end(), bookId) !=
           borrowedBooks_.end();
}

// Format: id|name|email|borrowedId1,borrowedId2,...
std::string Member::serialize() const {
    std::ostringstream oss;
    oss << id_ << '|' << name_ << '|' << email_ << '|';
    for (size_t i = 0; i < borrowedBooks_.size(); ++i) {
        oss << borrowedBooks_[i];
        if (i + 1 < borrowedBooks_.size()) {
            oss << ',';
        }
    }
    return oss.str();
}

Member Member::deserialize(const std::string& line) {
    std::vector<std::string> parts;
    std::string current;
    std::istringstream iss(line);

    while (std::getline(iss, current, '|')) {
        parts.push_back(current);
    }

    Member member;
    if (parts.size() >= 3) {
        member.id_ = std::stoi(parts[0]);
        member.name_ = parts[1];
        member.email_ = parts[2];

        if (parts.size() >= 4 && !parts[3].empty()) {
            std::istringstream ids(parts[3]);
            std::string idStr;
            while (std::getline(ids, idStr, ',')) {
                if (!idStr.empty()) {
                    member.borrowedBooks_.push_back(std::stoi(idStr));
                }
            }
        }
    }
    return member;
}
