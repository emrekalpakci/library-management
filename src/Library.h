#ifndef LIBRARY_H
#define LIBRARY_H

#include "Book.h"
#include "Member.h"
#include <string>
#include <vector>

// Tüm kitap ve üye işlemlerini yöneten ana sınıf.
// Veriler basit metin dosyalarında saklanır.
class Library {
public:
    Library(std::string booksFile, std::string membersFile);

    // Kitap işlemleri
    void addBook(const std::string& title, const std::string& author,
                 const std::string& isbn);
    bool removeBook(int bookId);
    void listBooks() const;
    void searchBooks(const std::string& keyword) const;

    // Üye işlemleri
    void addMember(const std::string& name, const std::string& email);
    void listMembers() const;

    // Ödünç alma / iade
    bool borrowBook(int memberId, int bookId);
    bool returnBook(int memberId, int bookId);

    // Kalıcılık
    void load();
    void save() const;

private:
    Book* findBook(int bookId);
    Member* findMember(int memberId);
    int nextBookId() const;
    int nextMemberId() const;

    std::vector<Book> books_;
    std::vector<Member> members_;
    std::string booksFile_;
    std::string membersFile_;
};

#endif // LIBRARY_H
