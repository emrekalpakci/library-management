#ifndef MEMBER_H
#define MEMBER_H

#include <string>
#include <vector>

// Kütüphane üyesini ve ödünç aldığı kitap id'lerini tutar.
class Member {
public:
    Member() = default;
    Member(int id, std::string name, std::string email);

    int getId() const { return id_; }
    const std::string& getName() const { return name_; }
    const std::string& getEmail() const { return email_; }
    const std::vector<int>& getBorrowedBooks() const { return borrowedBooks_; }

    void borrowBook(int bookId);
    bool returnBook(int bookId);
    bool hasBorrowed(int bookId) const;

    std::string serialize() const;
    static Member deserialize(const std::string& line);

private:
    int id_ = 0;
    std::string name_;
    std::string email_;
    std::vector<int> borrowedBooks_;
};

#endif // MEMBER_H
