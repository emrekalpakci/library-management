#ifndef BOOK_H
#define BOOK_H

#include <string>

// Kütüphanedeki tek bir kitabı temsil eden sınıf.
class Book {
public:
    Book() = default;
    Book(int id, std::string title, std::string author, std::string isbn);

    int getId() const { return id_; }
    const std::string& getTitle() const { return title_; }
    const std::string& getAuthor() const { return author_; }
    const std::string& getIsbn() const { return isbn_; }
    bool isAvailable() const { return available_; }

    void setAvailable(bool available) { available_ = available; }

    // Dosyaya yazmak / dosyadan okumak için kullanılan basit serileştirme.
    std::string serialize() const;
    static Book deserialize(const std::string& line);

private:
    int id_ = 0;
    std::string title_;
    std::string author_;
    std::string isbn_;
    bool available_ = true;
};

#endif // BOOK_H
