#ifndef BOOK_H
#define BOOK_H

#include <string>
using namespace std;

// Book structure for linked list node
struct Book {
    int id;
    string title;
    string author;
    int year;
    string genre;
    string isbn;
    Book* next;
    
    // Constructor
    Book(int i, string t, string a, int y, string g, string is) 
        : id(i), title(t), author(a), year(y), genre(g), isbn(is), next(nullptr) {}
};

// Library Management Class
class Library {
private:
    Book* head;
    int nextId;
    
    // Helper function to get book at position
    Book* getBookAt(int position);
    
public:
    // Constructor and Destructor
    Library();
    ~Library();
    
    // Core Operations
    void addBook(string title, string author, int year, string genre, string isbn);
    void deleteBook(int id);
    Book* searchBookById(int id);
    Book* searchBookByTitle(string title);
    void displayBooks();
    void displayBooksByGenre(string genre);
    void displayGenreStatistics();
    
    // Sorting
    void sortByTitle();
    void sortByYear();
    void sortByGenre();
    
    // File Operations
    void saveToFile(string filename);
    void loadFromFile(string filename);
    void generateSampleBooks();
    
    // Utility
    bool isEmpty();
    int getBookCount();
    int getBookCountByGenre(string genre);
};

#endif