#include "Library.h"
#include <iostream>
#include <limits>
#include <string>

namespace {

void printMenu() {
    std::cout << "\n========= KÜTÜPHANE YÖNETIM SISTEMI =========\n"
              << "1.  Kitap ekle\n"
              << "2.  Kitap sil\n"
              << "3.  Kitaplari listele\n"
              << "4.  Kitap ara\n"
              << "5.  Üye ekle\n"
              << "6.  Üyeleri listele\n"
              << "7.  Kitap odünç al\n"
              << "8.  Kitap iade et\n"
              << "0.  Çikis (kaydet)\n"
              << "=============================================\n"
              << "Seçiminiz: ";
}

// Güvenli tamsayı okuma (hatalı girişte tekrar sorar).
int readInt(const std::string& prompt) {
    int value;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return value;
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Geçersiz giris, lütfen bir sayi girin.\n";
    }
}

std::string readLine(const std::string& prompt) {
    std::cout << prompt;
    std::string value;
    std::getline(std::cin, value);
    return value;
}

}  // namespace

int main() {
    Library library("data/books.txt", "data/members.txt");
    library.load();

    bool running = true;
    while (running) {
        printMenu();
        int choice = readInt("");

        switch (choice) {
            case 1: {
                std::string title = readLine("Kitap adi: ");
                std::string author = readLine("Yazar: ");
                std::string isbn = readLine("ISBN: ");
                library.addBook(title, author, isbn);
                break;
            }
            case 2: {
                int id = readInt("Silinecek kitap id: ");
                library.removeBook(id);
                break;
            }
            case 3:
                library.listBooks();
                break;
            case 4: {
                std::string keyword = readLine("Aranacak kelime: ");
                library.searchBooks(keyword);
                break;
            }
            case 5: {
                std::string name = readLine("Üye adi: ");
                std::string email = readLine("E-posta: ");
                library.addMember(name, email);
                break;
            }
            case 6:
                library.listMembers();
                break;
            case 7: {
                int memberId = readInt("Üye id: ");
                int bookId = readInt("Kitap id: ");
                library.borrowBook(memberId, bookId);
                break;
            }
            case 8: {
                int memberId = readInt("Üye id: ");
                int bookId = readInt("Kitap id: ");
                library.returnBook(memberId, bookId);
                break;
            }
            case 0:
                library.save();
                std::cout << "Veriler kaydedildi. Görüsmek üzere!\n";
                running = false;
                break;
            default:
                std::cout << "Geçersiz seçim.\n";
                break;
        }
    }

    return 0;
}
