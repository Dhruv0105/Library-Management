#include <iostream>
#include <limits>
#include "book.h"

using namespace std;

void displayMenu() {
    cout << "\n╔════════════════════════════════════════╗\n";
    cout << "║   LIBRARY MANAGEMENT SYSTEM            ║\n";
    cout << "╚════════════════════════════════════════╝\n";
    cout << "  1.  Add Book\n  2.  Delete Book\n  3.  Search Book by ID\n";
    cout << "  4.  Search Book by Title\n  5.  Display All Books\n";
    cout << "  6.  Display Books by Genre\n  7.  Display Genre Statistics\n";
    cout << "  8.  Sort Books by Title\n  9.  Sort Books by Year\n";
    cout << "  10. Sort Books by Genre\n  11. Generate 1000 Sample Books\n";
    cout << "  12. Save to File\n  13. Load from File\n  0.  Exit\n";
    cout << "─────────────────────────────────────────\n  Enter your choice: ";
}

void pressEnter() {
    cout << "\nPress Enter to continue...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

int main() {
    Library library;
    int choice;
    string filename = "books.txt";
    library.loadFromFile(filename);
    do {
        displayMenu();
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "\nInvalid input!\n";
            pressEnter();
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        switch (choice) {
            case 1: {
                string title, author, genre, isbn;
                int year;
                cout << "\nEnter Title: "; getline(cin, title);
                cout << "Enter Author: "; getline(cin, author);
                cout << "Enter Year: ";
                while (!(cin >> year) || year < 0 || year > 2025) {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "Invalid year: ";
                }
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Enter Genre: "; getline(cin, genre);
                cout << "Enter ISBN: "; getline(cin, isbn);
                library.addBook(title, author, year, genre, isbn);
                pressEnter();
                break;
            }
            case 2: {
                int id;
                cout << "\nEnter Book ID to delete: ";
                if (cin >> id) library.deleteBook(id);
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                pressEnter();
                break;
            }
            case 3: {
                int id;
                cout << "\nEnter Book ID: ";
                if (cin >> id) {
                    Book* b = library.searchBookById(id);
                    if (b) {
                        cout << "\nFound!\nID: " << b->id << "\nTitle: " << b->title 
                             << "\nAuthor: " << b->author << "\nYear: " << b->year 
                             << "\nGenre: " << b->genre << "\nISBN: " << b->isbn << "\n";
                    } else cout << "\nNot found!\n";
                }
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                pressEnter();
                break;
            }
            case 4: {
                string title;
                cout << "\nEnter Title: "; getline(cin, title);
                Book* b = library.searchBookByTitle(title);
                if (b) {
                    cout << "\nFound!\nID: " << b->id << "\nTitle: " << b->title 
                         << "\nAuthor: " << b->author << "\nYear: " << b->year 
                         << "\nGenre: " << b->genre << "\nISBN: " << b->isbn << "\n";
                } else cout << "\nNot found!\n";
                pressEnter();
                break;
            }
            case 5: library.displayBooks(); pressEnter(); break;
            case 6: {
                string genre;
                cout << "\nGenres: History, Science, Mathematics, Literature, Philosophy,\n";
                cout << "Technology, Art, Biography, Psychology, Economics\n";
                cout << "Enter Genre: "; getline(cin, genre);
                library.displayBooksByGenre(genre);
                pressEnter();
                break;
            }
            case 7: library.displayGenreStatistics(); pressEnter(); break;
            case 8: library.sortByTitle(); library.displayBooks(); pressEnter(); break;
            case 9: library.sortByYear(); library.displayBooks(); pressEnter(); break;
            case 10: library.sortByGenre(); library.displayBooks(); pressEnter(); break;
            case 11: {
                char c;
                cout << "\nGenerate 1000 books? (y/n): "; cin >> c;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                if (c == 'y' || c == 'Y') library.generateSampleBooks();
                pressEnter();
                break;
            }
            case 12: library.saveToFile(filename); pressEnter(); break;
            case 13: library.loadFromFile(filename); pressEnter(); break;
            case 0: library.saveToFile(filename); cout << "\nGoodbye!\n\n"; break;
            default: cout << "\nInvalid choice!\n"; pressEnter(); break;
        }
    } while (choice != 0);
    return 0;
}