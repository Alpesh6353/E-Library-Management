#include <iostream>
#include <string>
#include <functional>
#include <stack>

using namespace std;

// Structure to represent a book
struct Book {
    int id;
    string title;
    string author;
    bool isBorrowed;
    Book* next;
};

// Class to manage the library
class Library {
private:
    Book* head;
    stack<function<void()>> undoStack;

    // Helper function to push undo actions
    void pushUndo(const function<void()>& action) {
        undoStack.push(action);
    }

public:
    Library() : head(nullptr) {}

    // Function to add a book
    void addBook(int id, const string& title, const string& author) {
        Book* newBook = new Book{id, title, author, false, head};
        head = newBook;
        pushUndo([this, newBook]() {
            removeBook(newBook->id);
        });
        cout << "Book added: " << title << endl;
    }

    // Function to remove a book
    void removeBook(int id) {
        Book* temp = head;
        Book* prev = nullptr;
        while (temp && temp->id != id) {
            prev = temp;
            temp = temp->next;
        }
        if (temp) {
            if (prev) prev->next = temp->next;
            else head = temp->next;
            delete temp;
            cout << "Book removed." << endl;
        } else {
            cout << "Book not found." << endl;
        }
    }

    // Function to borrow a book
    void borrowBook(int id) {
        Book* temp = head;
        while (temp && temp->id != id) {
            temp = temp->next;
        }
        if (temp && !temp->isBorrowed) {
            temp->isBorrowed = true;
            pushUndo([this, temp]() {
                temp->isBorrowed = false;
            });
            cout << "Book borrowed: " << temp->title << endl;
        } else {
            cout << "Book not available." << endl;
        }
    }

    // Function to return a book
    void returnBook(int id) {
        Book* temp = head;
        while (temp && temp->id != id) {
            temp = temp->next;
        }
        if (temp && temp->isBorrowed) {
            temp->isBorrowed = false;
            pushUndo([this, temp]() {
                temp->isBorrowed = true;
            });
            cout << "Book returned: " << temp->title << endl;
        } else {
            cout << "Book not borrowed." << endl;
        }
    }

    // Function to undo the last action
    void undo() {
        if (!undoStack.empty()) {
            undoStack.top()();
            undoStack.pop();
        } else {
            cout << "No actions to undo." << endl;
        }
    }

    // Function to search for books by title or author
    void searchBook(const string& keyword) {
        Book* temp = head;
        while (temp) {
            if (temp->title.find(keyword) != string::npos || temp->author.find(keyword) != string::npos) {
                cout << "Found: " << temp->title << " by " << temp->author << endl;
            }
            temp = temp->next;
        }
    }
};

// Main function to demonstrate the library system
int main() {
    Library lib;
    lib.addBook(1, "1984", "George Orwell");
    lib.addBook(2, "To Kill a Mockingbird", "Harper Lee");
    lib.borrowBook(1);
    lib.searchBook("Harper");
    lib.undo();
    lib.removeBook(2);
    lib.undo();
    return 0;
}
