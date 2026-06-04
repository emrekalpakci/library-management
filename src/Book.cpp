#include "Book.h"
#include <sstream>
#include <vector>

Book::Book(int id, std::string title, std::string author, std::string isbn)
    : id_(id),
      title_(std::move(title)),
      author_(std::move(author)),
      isbn_(std::move(isbn)),
      available_(true) {}

// Alanları '|' ile ayırarak tek satıra çeviriyoruz.
std::string Book::serialize() const {
    std::ostringstream oss;
    oss << id_ << '|' << title_ << '|' << author_ << '|' << isbn_ << '|'
        << (available_ ? 1 : 0);
    return oss.str();
}

Book Book::deserialize(const std::string& line) {
    std::vector<std::string> parts;
    std::string current;
    std::istringstream iss(line);

    while (std::getline(iss, current, '|')) {
        parts.push_back(current);
    }

    Book book;
    if (parts.size() >= 5) {
        book.id_ = std::stoi(parts[0]);
        book.title_ = parts[1];
        book.author_ = parts[2];
        book.isbn_ = parts[3];
        book.available_ = (parts[4] == "1");
    }
    return book;
}
