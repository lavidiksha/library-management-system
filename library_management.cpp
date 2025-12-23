#include <iostream>
#include <vector>
#include <algorithm>
#include <stack>
#include <queue>
using namespace std;

// Book structure
struct Book {
    int id;
    string name;
    int priority; // higher = more demand
};

// For Heap (priority queue)
struct Compare {
    bool operator()(Book const &b1, Book const &b2) {
        return b1.priority < b2.priority;
    }
};

vector<Book> books;
stack<Book> issuedBooks;

// Add book
void addBook() {
    Book b;
    cout << "Enter Book ID: ";
    cin >> b.id;
    cout << "Enter Book Name: ";
    cin >> b.name;
    cout << "Enter Priority (1-10): ";
    cin >> b.priority;
    books.push_back(b);
    sort(books.begin(), books.end(),
         [](Book a, Book b) { return a.id < b.id; });
    cout << "Book Added Successfully!\n";
}

// Display books
void displayBooks() {
    for (auto b : books) {
        cout << "ID: " << b.id << " Name: " << b.name
             << " Priority: " << b.priority << endl;
    }
}

// Binary Search
void searchBook() {
    int key;
    cout << "Enter Book ID to search: ";
    cin >> key;

    int low = 0, high = books.size() - 1;
    while (low <= high) {
        int mid = (low + high) / 2;
        if (books[mid].id == key) {
            cout << "Book Found: " << books[mid].name << endl;
            return;
        } else if (books[mid].id < key)
            low = mid + 1;
        else
            high = mid - 1;
    }
    cout << "Book Not Found!\n";
}

// Issue book (Stack)
void issueBook() {
    if (books.empty()) {
        cout << "No books available.\n";
        return;
    }
    issuedBooks.push(books.back());
    books.pop_back();
    cout << "Book Issued Successfully!\n";
}

// Undo issue
void undoIssue() {
    if (issuedBooks.empty()) {
        cout << "No issue to undo.\n";
        return;
    }
    books.push_back(issuedBooks.top());
    issuedBooks.pop();
    cout << "Last Issue Undone!\n";
}

// Priority books (Heap)
void showPriorityBooks() {
    priority_queue<Book, vector<Book>, Compare> pq;
    for (auto b : books)
        pq.push(b);

    cout << "Books by Priority:\n";
    while (!pq.empty()) {
        Book b = pq.top();
        pq.pop();
        cout << b.name << " (Priority " << b.priority << ")\n";
    }
}

// Main Menu
int main() {
    int choice;
    do {
        cout << "\n1.Add Book\n2.Display Books\n3.Search Book\n";
        cout << "4.Issue Book\n5.Undo Issue\n6.Show Priority Books\n7.Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
        case 1: addBook(); break;
        case 2: displayBooks(); break;
        case 3: searchBook(); break;
        case 4: issueBook(); break;
        case 5: undoIssue(); break;
        case 6: showPriorityBooks(); break;
        case 7: cout << "Exiting...\n"; break;
        default: cout << "Invalid Choice\n";
        }
    } while (choice != 7);

    return 0;
}