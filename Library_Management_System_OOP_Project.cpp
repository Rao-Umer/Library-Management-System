#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
#include <limits>

using namespace std;

/* ------------------ Abstract base class (Abstraction) ------------------ */
class LibraryItem {
protected:
    int id;
    string title;

public:
    LibraryItem(int id_ = 0, const string &title_ = "") : id(id_), title(title_) {}
    virtual ~LibraryItem() {}

    // pure virtual -> makes this class abstract
    virtual void display() const = 0;

    // common accessors
    int getID() const { return id; }
    string getTitle() const { return title; }
};

/* ------------------ Derived class Book (Inheritance, Polymorphism) ------------------ */
class Book : public LibraryItem {
private:
    string author;
    bool isAvailable;

public:
    Book(int id_, const string &title_, const string &author_)
        : LibraryItem(id_, title_), author(author_), isAvailable(true) {}

    virtual ~Book() {}

    // Book-specific actions
    void issue() {
        if (!isAvailable) {
            cout << "Book is already issued.\n";
        } else {
            isAvailable = false;
            cout << "Book issued successfully.\n";
        }
    }

    void returnBook() {
        if (isAvailable) {
            cout << "Book was not issued.\n";
        } else {
            isAvailable = true;
            cout << "Book returned successfully.\n";
        }
    }

    void update(const string &newTitle, const string &newAuthor) {
        title = newTitle;
        author = newAuthor;
    }

    bool available() const { return isAvailable; }
    string getAuthor() const { return author; }

    // polymorphic display
    virtual void display() const {
        cout << "ID: " << id
             << " | Title: " << title
             << " | Author: " << author
             << " | Status: " << (isAvailable ? "Available" : "Issued")
             << "\n";
    }
};

/* ------------------ User class ------------------ */
class User {
private:
    string name;
    string studentID;

public:
    void input() {
        // ensure input buffer is clear
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Enter Name: ";
        getline(cin, name);
        cout << "Enter Student ID (letters/numbers allowed): ";
        getline(cin, studentID);
    }

    void show() const {
        cout << "Welcome, " << name << " (ID: " << studentID << ")\n";
    }
};

/* ------------------ Library class (Aggregation of LibraryItem*) ------------------ */
class Library {
private:
    vector<LibraryItem*> items; // we store base-class pointers (polymorphism)

    // helper to read a whole line safely after numeric input
    void clearLine() {
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    // find index by ID, returns -1 if not found
    int findIndexByID(int id) const {
        for (size_t i = 0; i < items.size(); ++i)
            if (items[i]->getID() == id) return (int)i;
        return -1;
    }

public:
    Library() {}
    ~Library() {
        // free allocated memory
        for (size_t i = 0; i < items.size(); ++i)
            delete items[i];
        items.clear();
    }

    // add a Book
    void addBook() {
        int id;
        string title, author;
        cout << "Enter Book ID: ";
        cin >> id;
        clearLine();
        cout << "Enter Book Title: ";
        getline(cin, title);
        cout << "Enter Author Name: ";
        getline(cin, author);

        // check duplicate ID
        if (findIndexByID(id) != -1) {
            cout << "A book with this ID already exists. Add aborted.\n";
            return;
        }

        Book *b = new Book(id, title, author);
        items.push_back(b);
        cout << "Book added successfully.\n";
    }

    // view all items
    void viewBooks() const {
        if (items.empty()) {
            cout << "No books available.\n";
            return;
        }
        for (size_t i = 0; i < items.size(); ++i)
            items[i]->display();
    }

    // search by ID
    void searchByID() const {
        int id;
        cout << "Enter Book ID: ";
        cin >> id;
        int idx = findIndexByID(id);
        if (idx == -1) {
            cout << "Book not found.\n";
            return;
        }
        items[idx]->display();
    }

    // search by title (exact match)
    void searchByTitle() const {
        string title;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Enter Book Title: ";
        getline(cin, title);

        bool found = false;
        for (size_t i = 0; i < items.size(); ++i) {
            if (items[i]->getTitle() == title) {
                items[i]->display();
                found = true;
            }
        }
        if (!found) cout << "No books found with that title.\n";
    }

    // search by author (works only for Book objects via dynamic_cast)
    void searchByAuthor() const {
        string author;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Enter Author Name: ";
        getline(cin, author);

        bool found = false;
        for (size_t i = 0; i < items.size(); ++i) {
            const Book *b = dynamic_cast<const Book*>(items[i]);
            if (b != NULL && b->getAuthor() == author) {
                b->display();
                found = true;
            }
        }
        if (!found) cout << "No books found by this author.\n";
    }

    // delete by ID
    void deleteByID() {
        int id;
        cout << "Enter Book ID to delete: ";
        cin >> id;
        int idx = findIndexByID(id);
        if (idx == -1) {
            cout << "Book not found.\n";
            return;
        }
        delete items[idx];
        items.erase(items.begin() + idx);
        cout << "Book deleted.\n";
    }

    // delete by title (first match)
    void deleteByTitle() {
        string title;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Enter Book Title to delete: ";
        getline(cin, title);

        for (size_t i = 0; i < items.size(); ++i) {
            if (items[i]->getTitle() == title) {
                delete items[i];
                items.erase(items.begin() + i);
                cout << "Book deleted.\n";
                return;
            }
        }
        cout << "Book not found.\n";
    }

    // issue a book by ID
    void issueBook() {
        int id;
        cout << "Enter Book ID to issue: ";
        cin >> id;
        int idx = findIndexByID(id);
        if (idx == -1) {
            cout << "Book not found.\n";
            return;
        }
        Book *b = dynamic_cast<Book*>(items[idx]);
        if (b != NULL) b->issue();
        else cout << "Item is not a book and cannot be issued.\n";
    }

    // return a book by ID
    void returnBook() {
        int id;
        cout << "Enter Book ID to return: ";
        cin >> id;
        int idx = findIndexByID(id);
        if (idx == -1) {
            cout << "Book not found.\n";
            return;
        }
        Book *b = dynamic_cast<Book*>(items[idx]);
        if (b != NULL) b->returnBook();
        else cout << "Item is not a book and cannot be returned.\n";
    }

    // update book details by ID
    void updateBook() {
        int id;
        cout << "Enter Book ID to update: ";
        cin >> id;
        int idx = findIndexByID(id);
        if (idx == -1) {
            cout << "Book not found.\n";
            return;
        }

        Book *b = dynamic_cast<Book*>(items[idx]);
        if (b == NULL) {
            cout << "Item is not a book and cannot be updated.\n";
            return;
        }

        string newTitle, newAuthor;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Enter new Title: ";
        getline(cin, newTitle);
        cout << "Enter new Author: ";
        getline(cin, newAuthor);
        b->update(newTitle, newAuthor);
        cout << "Book updated.\n";
    }

    // sort books by ID (simple wrapper over std::sort using a comparator)
    static bool compareByID(const LibraryItem* a, const LibraryItem* b) {
        return a->getID() < b->getID();
    }

    void sortBooksByID() {
        if (items.size() < 2) {
            cout << "Not enough books to sort.\n";
            return;
        }
        sort(items.begin(), items.end(), compareByID);
        cout << "Books sorted by ID.\n";
    }

    // check availability
    void checkAvailability() const {
        int id;
        cout << "Enter Book ID to check availability: ";
        cin >> id;
        int idx = findIndexByID(id);
        if (idx == -1) {
            cout << "Book not found.\n";
            return;
        }
        const Book *b = dynamic_cast<const Book*>(items[idx]);
        if (b != NULL) {
            cout << "Book is " << (b->available() ? "Available" : "Issued") << ".\n";
        } else {
            cout << "Item is not a book.\n";
        }
    }
};

/* ------------------ Main (menu) ------------------ */
int main() {
    User user;
    Library library;
    user.input();
    user.show();

    int choice = 0;
    while (true) {
        cout << "\n--- Library Menu ---\n";
        cout << "1. Add Book\n";
        cout << "2. View All Books\n";
        cout << "3. Search Book (By ID)\n";
        cout << "4. Search Book (By Title)\n";
        cout << "5. Search Book (By Author)\n";
        cout << "6. Delete Book (By ID)\n";
        cout << "7. Delete Book (By Title)\n";
        cout << "8. Issue Book\n";
        cout << "9. Return Book\n";
        cout << "10. Update Book\n";
        cout << "11. Sort Books (By ID)\n";
        cout << "12. Check Availability\n";
        cout << "13. View User Info\n";
        cout << "14. Exit\n";
        cout << "Enter choice: ";
        if (!(cin >> choice)) {
            // handle non-integer input
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Please enter a number.\n";
            continue;
        }

        switch (choice) {
            case 1: library.addBook(); break;
            case 2: library.viewBooks(); break;
            case 3: library.searchByID(); break;
            case 4: library.searchByTitle(); break;
            case 5: library.searchByAuthor(); break;
            case 6: library.deleteByID(); break;
            case 7: library.deleteByTitle(); break;
            case 8: library.issueBook(); break;
            case 9: library.returnBook(); break;
            case 10: library.updateBook(); break;
            case 11: library.sortBooksByID(); break;
            case 12: library.checkAvailability(); break;
            case 13: user.show(); break;
            case 14: cout << "Thank you for using the Library Management System.\n"; return 0;
            default: cout << "Invalid choice. Try again.\n"; break;
        }
    }

    return 0;
}

