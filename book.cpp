#include "book.h"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <algorithm>

using namespace std;

Library::Library() : head(nullptr), nextId(1) {}

Library::~Library() {
    Book* current = head;
    while (current != nullptr) {
        Book* temp = current;
        current = current->next;
        delete temp;
    }
}

bool Library::isEmpty() {
    return head == nullptr;
}

int Library::getBookCount() {
    int count = 0;
    Book* current = head;
    while (current != nullptr) {
        count++;
        current = current->next;
    }
    return count;
}

int Library::getBookCountByGenre(string genre) {
    int count = 0;
    Book* current = head;
    while (current != nullptr) {
        if (current->genre == genre) {
            count++;
        }
        current = current->next;
    }
    return count;
}

Book* Library::getBookAt(int position) {
    Book* current = head;
    int index = 0;
    while (current != nullptr && index < position) {
        current = current->next;
        index++;
    }
    return current;
}

void Library::addBook(string title, string author, int year, string genre, string isbn) {
    Book* newBook = new Book(nextId++, title, author, year, genre, isbn);
    if (head == nullptr) {
        head = newBook;
    } else {
        Book* current = head;
        while (current->next != nullptr) {
            current = current->next;
        }
        current->next = newBook;
    }
    cout << "\nBook added successfully! (ID: " << newBook->id << ")\n";
}

void Library::deleteBook(int id) {
    if (isEmpty()) {
        cout << "\nLibrary is empty!\n";
        return;
    }
    if (head->id == id) {
        Book* temp = head;
        head = head->next;
        delete temp;
        cout << "\nBook deleted successfully!\n";
        return;
    }
    Book* current = head;
    while (current->next != nullptr && current->next->id != id) {
        current = current->next;
    }
    if (current->next == nullptr) {
        cout << "\nBook with ID " << id << " not found!\n";
        return;
    }
    Book* temp = current->next;
    current->next = current->next->next;
    delete temp;
    cout << "\nBook deleted successfully!\n";
}

Book* Library::searchBookById(int id) {
    Book* current = head;
    while (current != nullptr) {
        if (current->id == id) {
            return current;
        }
        current = current->next;
    }
    return nullptr;
}

Book* Library::searchBookByTitle(string title) {
    transform(title.begin(), title.end(), title.begin(), ::tolower);
    Book* current = head;
    while (current != nullptr) {
        string bookTitle = current->title;
        transform(bookTitle.begin(), bookTitle.end(), bookTitle.begin(), ::tolower);
        if (bookTitle.find(title) != string::npos) {
            return current;
        }
        current = current->next;
    }
    return nullptr;
}

void Library::displayBooks() {
    if (isEmpty()) {
        cout << "\nNo books in the library!\n";
        return;
    }
    cout << "\n" << string(100, '=') << "\n";
    cout << left << setw(5) << "ID" << setw(30) << "Title" << setw(20) << "Author" 
         << setw(6) << "Year" << setw(15) << "Genre" << setw(15) << "ISBN" << "\n";
    cout << string(100, '=') << "\n";
    Book* current = head;
    int count = 0;
    while (current != nullptr && count < 50) {
        cout << left << setw(5) << current->id << setw(30) << current->title.substr(0, 28)
             << setw(20) << current->author.substr(0, 18) << setw(6) << current->year
             << setw(15) << current->genre.substr(0, 13) << setw(15) << current->isbn << "\n";
        current = current->next;
        count++;
    }
    if (current != nullptr) {
        cout << "... (showing first 50 books)\n";
    }
    cout << string(100, '=') << "\n";
    cout << "Total Books: " << getBookCount() << "\n";
}

void Library::displayBooksByGenre(string genre) {
    if (isEmpty()) {
        cout << "\nNo books in the library!\n";
        return;
    }
    cout << "\n=== Books in Genre: " << genre << " ===\n";
    cout << string(100, '=') << "\n";
    cout << left << setw(5) << "ID" << setw(30) << "Title" << setw(20) << "Author" 
         << setw(6) << "Year" << setw(15) << "ISBN" << "\n";
    cout << string(100, '=') << "\n";
    int count = 0;
    Book* current = head;
    while (current != nullptr) {
        if (current->genre == genre) {
            cout << left << setw(5) << current->id << setw(30) << current->title.substr(0, 28)
                 << setw(20) << current->author.substr(0, 18) << setw(6) << current->year
                 << setw(15) << current->isbn << "\n";
            count++;
        }
        current = current->next;
    }
    if (count == 0) {
        cout << "No books found in this genre.\n";
    } else {
        cout << string(100, '=') << "\n";
        cout << "Total Books in " << genre << ": " << count << "\n";
    }
}

void Library::displayGenreStatistics() {
    string genres[] = {"History", "Science", "Mathematics", "Literature", "Philosophy", 
                       "Technology", "Art", "Biography", "Psychology", "Economics"};
    cout << "\n" << string(60, '=') << "\n";
    cout << "           LIBRARY GENRE STATISTICS\n";
    cout << string(60, '=') << "\n";
    cout << left << setw(20) << "Genre" << setw(15) << "Book Count" << "\n";
    cout << string(60, '-') << "\n";
    for (int i = 0; i < 10; i++) {
        int count = getBookCountByGenre(genres[i]);
        cout << left << setw(20) << genres[i] << setw(15) << count << "\n";
    }
    cout << string(60, '=') << "\n";
    cout << "Total Books: " << getBookCount() << "\n";
}

void Library::sortByTitle() {
    if (isEmpty() || head->next == nullptr) return;
    bool swapped;
    do {
        swapped = false;
        Book* current = head;
        while (current->next != nullptr) {
            string title1 = current->title;
            string title2 = current->next->title;
            transform(title1.begin(), title1.end(), title1.begin(), ::tolower);
            transform(title2.begin(), title2.end(), title2.begin(), ::tolower);
            if (title1 > title2) {
                swap(current->id, current->next->id);
                swap(current->title, current->next->title);
                swap(current->author, current->next->author);
                swap(current->year, current->next->year);
                swap(current->genre, current->next->genre);
                swap(current->isbn, current->next->isbn);
                swapped = true;
            }
            current = current->next;
        }
    } while (swapped);
    cout << "\nBooks sorted by title!\n";
}

void Library::sortByYear() {
    if (isEmpty() || head->next == nullptr) return;
    bool swapped;
    do {
        swapped = false;
        Book* current = head;
        while (current->next != nullptr) {
            if (current->year > current->next->year) {
                swap(current->id, current->next->id);
                swap(current->title, current->next->title);
                swap(current->author, current->next->author);
                swap(current->year, current->next->year);
                swap(current->genre, current->next->genre);
                swap(current->isbn, current->next->isbn);
                swapped = true;
            }
            current = current->next;
        }
    } while (swapped);
    cout << "\nBooks sorted by year!\n";
}

void Library::sortByGenre() {
    if (isEmpty() || head->next == nullptr) return;
    bool swapped;
    do {
        swapped = false;
        Book* current = head;
        while (current->next != nullptr) {
            if (current->genre > current->next->genre) {
                swap(current->id, current->next->id);
                swap(current->title, current->next->title);
                swap(current->author, current->next->author);
                swap(current->year, current->next->year);
                swap(current->genre, current->next->genre);
                swap(current->isbn, current->next->isbn);
                swapped = true;
            }
            current = current->next;
        }
    } while (swapped);
    cout << "\nBooks sorted by genre!\n";
}

void Library::saveToFile(string filename) {
    ofstream file(filename);
    if (!file.is_open()) {
        cout << "\nError opening file for writing!\n";
        return;
    }
    Book* current = head;
    while (current != nullptr) {
        file << current->id << "|" << current->title << "|" << current->author << "|" 
             << current->year << "|" << current->genre << "|" << current->isbn << "\n";
        current = current->next;
    }
    file.close();
    cout << "\nBooks saved to " << filename << " successfully!\n";
}

void Library::loadFromFile(string filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        cout << "\nFile not found. Use option 11 to generate sample books.\n";
        return;
    }
    Book* current = head;
    while (current != nullptr) {
        Book* temp = current;
        current = current->next;
        delete temp;
    }
    head = nullptr;
    nextId = 1;
    string line;
    int maxId = 0;
    while (getline(file, line)) {
        if (line.empty()) continue;
        int id, year;
        string title, author, genre, isbn;
        size_t pos1 = line.find('|');
        size_t pos2 = line.find('|', pos1 + 1);
        size_t pos3 = line.find('|', pos2 + 1);
        size_t pos4 = line.find('|', pos3 + 1);
        size_t pos5 = line.find('|', pos4 + 1);
        if (pos1 != string::npos && pos2 != string::npos && pos3 != string::npos && 
            pos4 != string::npos && pos5 != string::npos) {
            id = stoi(line.substr(0, pos1));
            title = line.substr(pos1 + 1, pos2 - pos1 - 1);
            author = line.substr(pos2 + 1, pos3 - pos2 - 1);
            year = stoi(line.substr(pos3 + 1, pos4 - pos3 - 1));
            genre = line.substr(pos4 + 1, pos5 - pos4 - 1);
            isbn = line.substr(pos5 + 1);
            Book* newBook = new Book(id, title, author, year, genre, isbn);
            if (head == nullptr) {
                head = newBook;
            } else {
                Book* curr = head;
                while (curr->next != nullptr) {
                    curr = curr->next;
                }
                curr->next = newBook;
            }
            if (id > maxId) maxId = id;
        }
    }
    nextId = maxId + 1;
    file.close();
    cout << "\nBooks loaded from " << filename << " successfully! Total: " << getBookCount() << " books\n";
}

void Library::generateSampleBooks() {
    cout << "\nGenerating 1000 sample books (100 per genre)...\n";
    string genres[] = {"History", "Science", "Mathematics", "Literature", "Philosophy", 
                       "Technology", "Art", "Biography", "Psychology", "Economics"};
    string titles[] = {"Introduction to", "Advanced", "The Complete Guide to", "Mastering", 
                       "Fundamentals of", "The Art of", "Understanding", "Exploring", 
                       "The Science of", "A Journey Through"};
    string authors[] = {"John Smith", "Mary Johnson", "David Williams", "Sarah Brown", 
                        "Michael Jones", "Emma Davis", "James Wilson", "Lisa Anderson", 
                        "Robert Taylor", "Jennifer Martinez"};
    
    for (int g = 0; g < 10; g++) {
        for (int i = 0; i < 100; i++) {
            string title = titles[i % 10] + " " + genres[g] + " Vol " + to_string(i + 1);
            string author = authors[i % 10];
            int year = 1900 + (i % 125);
            string isbn = "978-" + to_string(g) + "-" + to_string(10000 + i);
            addBook(title, author, year, genres[g], isbn);
        }
    }
    cout << "\nSuccessfully generated 1000 books across 10 genres!\n";
    displayGenreStatistics();
}