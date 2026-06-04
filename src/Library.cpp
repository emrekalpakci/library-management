#include "Library.h"
#include <algorithm>
#include <fstream>
#include <iostream>

Library::Library(std::string booksFile, std::string membersFile)
    : booksFile_(std::move(booksFile)), membersFile_(std::move(membersFile)) {}

// --- Yardımcı fonksiyonlar ---

Book* Library::findBook(int bookId) {
    for (auto& book : books_) {
        if (book.getId() == bookId) {
            return &book;
        }
    }
    return nullptr;
}

Member* Library::findMember(int memberId) {
    for (auto& member : members_) {
        if (member.getId() == memberId) {
            return &member;
        }
    }
    return nullptr;
}

int Library::nextBookId() const {
    int maxId = 0;
    for (const auto& book : books_) {
        maxId = std::max(maxId, book.getId());
    }
    return maxId + 1;
}

int Library::nextMemberId() const {
    int maxId = 0;
    for (const auto& member : members_) {
        maxId = std::max(maxId, member.getId());
    }
    return maxId + 1;
}

// --- Kitap işlemleri ---

void Library::addBook(const std::string& title, const std::string& author,
                      const std::string& isbn) {
    books_.emplace_back(nextBookId(), title, author, isbn);
    std::cout << "Kitap eklendi: " << title << "\n";
}

bool Library::removeBook(int bookId) {
    auto it = std::remove_if(books_.begin(), books_.end(),
                             [bookId](const Book& b) { return b.getId() == bookId; });
    if (it != books_.end()) {
        books_.erase(it, books_.end());
        std::cout << "Kitap silindi (id: " << bookId << ")\n";
        return true;
    }
    std::cout << "Kitap bulunamadi (id: " << bookId << ")\n";
    return false;
}

void Library::listBooks() const {
    if (books_.empty()) {
        std::cout << "Kayitli kitap yok.\n";
        return;
    }
    std::cout << "\n--- Kitaplar ---\n";
    for (const auto& book : books_) {
        std::cout << "[" << book.getId() << "] " << book.getTitle()
                  << " - " << book.getAuthor()
                  << " (ISBN: " << book.getIsbn() << ") "
                  << (book.isAvailable() ? "[Mevcut]" : "[Odunçte]") << "\n";
    }
}

void Library::searchBooks(const std::string& keyword) const {
    std::string lowerKeyword = keyword;
    std::transform(lowerKeyword.begin(), lowerKeyword.end(), lowerKeyword.begin(),
                   ::tolower);

    bool found = false;
    std::cout << "\n--- Arama sonuçlari: '" << keyword << "' ---\n";
    for (const auto& book : books_) {
        std::string title = book.getTitle();
        std::string author = book.getAuthor();
        std::transform(title.begin(), title.end(), title.begin(), ::tolower);
        std::transform(author.begin(), author.end(), author.begin(), ::tolower);

        if (title.find(lowerKeyword) != std::string::npos ||
            author.find(lowerKeyword) != std::string::npos) {
            std::cout << "[" << book.getId() << "] " << book.getTitle()
                      << " - " << book.getAuthor() << "\n";
            found = true;
        }
    }
    if (!found) {
        std::cout << "Eslesen kitap bulunamadi.\n";
    }
}

// --- Üye işlemleri ---

void Library::addMember(const std::string& name, const std::string& email) {
    members_.emplace_back(nextMemberId(), name, email);
    std::cout << "Üye eklendi: " << name << "\n";
}

void Library::listMembers() const {
    if (members_.empty()) {
        std::cout << "Kayitli üye yok.\n";
        return;
    }
    std::cout << "\n--- Üyeler ---\n";
    for (const auto& member : members_) {
        std::cout << "[" << member.getId() << "] " << member.getName()
                  << " (" << member.getEmail() << ") - Odunç: "
                  << member.getBorrowedBooks().size() << " kitap\n";
    }
}

// --- Ödünç alma / iade ---

bool Library::borrowBook(int memberId, int bookId) {
    Member* member = findMember(memberId);
    Book* book = findBook(bookId);

    if (!member) {
        std::cout << "Üye bulunamadi.\n";
        return false;
    }
    if (!book) {
        std::cout << "Kitap bulunamadi.\n";
        return false;
    }
    if (!book->isAvailable()) {
        std::cout << "Kitap su an müsait degil.\n";
        return false;
    }

    book->setAvailable(false);
    member->borrowBook(bookId);
    std::cout << member->getName() << " kitabi odunç aldi: " << book->getTitle()
              << "\n";
    return true;
}

bool Library::returnBook(int memberId, int bookId) {
    Member* member = findMember(memberId);
    Book* book = findBook(bookId);

    if (!member || !book) {
        std::cout << "Üye veya kitap bulunamadi.\n";
        return false;
    }
    if (!member->returnBook(bookId)) {
        std::cout << "Bu üye bu kitabi odunç almamis.\n";
        return false;
    }

    book->setAvailable(true);
    std::cout << "Kitap iade edildi: " << book->getTitle() << "\n";
    return true;
}

// --- Kalıcılık ---

void Library::load() {
    std::ifstream bookStream(booksFile_);
    if (bookStream.is_open()) {
        std::string line;
        while (std::getline(bookStream, line)) {
            if (!line.empty()) {
                books_.push_back(Book::deserialize(line));
            }
        }
    }

    std::ifstream memberStream(membersFile_);
    if (memberStream.is_open()) {
        std::string line;
        while (std::getline(memberStream, line)) {
            if (!line.empty()) {
                members_.push_back(Member::deserialize(line));
            }
        }
    }
}

void Library::save() const {
    std::ofstream bookStream(booksFile_);
    for (const auto& book : books_) {
        bookStream << book.serialize() << "\n";
    }

    std::ofstream memberStream(membersFile_);
    for (const auto& member : members_) {
        memberStream << member.serialize() << "\n";
    }
}
