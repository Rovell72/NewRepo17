#include <iostream>
#include <cstring>

using namespace std;

class Book {
private:
    char* title;
    char* author;
    int year;

public:
    Book(const char* t = "", const char* a = "", int y = 0) {
        title = new char[strlen(t) + 1];
        strcpy(title, t);
        author = new char[strlen(a) + 1];
        strcpy(author, a);
        year = y;
    }

    Book(const Book& other) {
        title = new char[strlen(other.title) + 1];
        strcpy(title, other.title);
        author = new char[strlen(other.author) + 1];
        strcpy(author, other.author);
        year = other.year;
    }

    ~Book() {
        delete[] title;
        delete[] author;
    }

    void setTitle(const char* t) {
        delete[] title;
        title = new char[strlen(t) + 1];
        strcpy(title, t);
    }

    void setAuthor(const char* a) {
        delete[] author;
        author = new char[strlen(a) + 1];
        strcpy(author, a);
    }

    void setYear(int y) {
        year = y;
    }

    void print() const {
        cout << "Title: " << title << ", Author: " << author << ", Year: " << year << endl;
    }
};

class Library {
private:
    char* name;
    Book* books;
    int bookCount;

public:
    Library(const char* n = "") {
        name = new char[strlen(n) + 1];
        strcpy(name, n);
        books = nullptr;
        bookCount = 0;
    }
    Library(const Library& other) {
        name = new char[strlen(other.name) + 1];
        strcpy(name, other.name);
        bookCount = other.bookCount;
        if (bookCount > 0) {
            books = new Book[bookCount];
            for (int i = 0; i < bookCount; i++) {
                books[i] = other.books[i];
            }
        }
        else {
            books = nullptr;
        }
    }
    ~Library() {
        delete[] name;
        delete[] books;
    }
    void addBook(const Book& b) {
        Book* temp = new Book[bookCount + 1];
        for (int i = 0; i < bookCount; i++) {
            temp[i] = books[i];
        }
        temp[bookCount] = b;
        delete[] books;
        books = temp;
        bookCount++;
    }
    void print() const {
        cout << "Library: " << name << endl;
        for (int i = 0; i < bookCount; i++) {
            cout << i + 1 << ". ";
            books[i].print();
        }
        cout << endl;
    }
};

int main() {
    Book b1("1984", "George Orwell", 1949);
    Book b2("Brave New World", "Aldous Huxley", 1932);

    Library lib("City Library");
    lib.addBook(b1);
    lib.addBook(b2);

    cout << "Original library:" << endl;
    lib.print();

    Library libCopy = lib;

    b1.setTitle("Animal Farm");
    lib.addBook(b1);

    cout << "Modified original library:" << endl;
    lib.print();

    cout << "Copied library (should be unchanged):" << endl;
    libCopy.print();
    return 0;
}
