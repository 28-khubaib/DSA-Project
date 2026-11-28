#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <cstdlib>
#include "Book.h"
#include "Search.h"
#include "RequestQueue.h"
#include "History.h"
#include "Graph.h"
#include "Sorting.h"
#include "Huffman.h"
using namespace std;

struct Library {
    BookStore store;
    RequestQueues queues;
    History history;
    CategoryGraph graph;
    Huffman huffman;
    string encodedBits;
    string encodedSource;
    bool hasEncoded;
    Library() : hasEncoded(false) {}
};

string trim(const string& s) {
    size_t a = s.find_first_not_of(" \t\r\n");
    if (a == string::npos) return "";
    size_t b = s.find_last_not_of(" \t\r\n");
    return s.substr(a, b - a + 1);
}

string readLine(const string& prompt) {
    while (true) {
        cout << prompt;
        string s;
        if (!getline(cin, s)) exit(0);
        s = trim(s);
        if (!s.empty()) return s;
        cout << "Input cannot be empty. Try again.\n";
    }
}

int readInt(const string& prompt) {
    while (true) {
        string s = readLine(prompt);
        try {
            size_t pos = 0;
            int v = stoi(s, &pos);
            if (pos == s.size()) return v;
        }
        catch (...) {
        }
        cout << "Invalid number. Try again.\n";
    }
}

int readPositive(const string& prompt) {
    while (true) {
        int v = readInt(prompt);
        if (v > 0) return v;
        cout << "Value must be greater than 0.\n";
    }
}

int readYear() {
    while (true) {
        int y = readInt("Year (1000-2100): ");
        if (y >= 1000 && y <= 2100) return y;
        cout << "Year out of range.\n";
    }
}

void printBooks(const vector<Book>& list) {
    if (list.empty()) {
        cout << "No books to show.\n";
        return;
    }
    cout << left << setw(8) << "ID" << setw(40) << "Title" << setw(22) << "Author"
        << setw(6) << "Year" << setw(16) << "Category" << "Status\n";
    cout << string(107, '-') << "\n";
    for (size_t i = 0; i < list.size(); i++) {
        const Book& b = list[i];
        string status = b.available ? "Available" : "Borrowed by U" + to_string(b.borrowedBy);
        cout << left << setw(8) << b.id << setw(40) << b.title << setw(22) << b.author
            << setw(6) << b.year << setw(16) << b.category << status << "\n";
    }
}

void printPath(const vector<string>& order) {
    for (size_t i = 0; i < order.size(); i++) {
        cout << order[i];
        if (i + 1 < order.size()) cout << " -> ";
    }
    cout << "\n";
}

void bookMenu(Library& lib) {
    while (true) {
        cout << "\n--- Book Management ---\n1. Add a book\n2. Display all books\n0. Back\n";
        int c = readInt("Choice: ");
        if (c == 0) return;
        if (c == 1) {
            int id = readPositive("BookID: ");
            if (lib.store.findById(id) != nullptr) {
                cout << "A book with this BookID already exists.\n";
                continue;
            }
            string title = readLine("Title: ");
            string author = readLine("Author: ");
            int year = readYear();
            string category = readLine("Category: ");
            lib.store.addBook(id, title, author, year, category);
            cout << "Book added.\n";
            if (lib.graph.addCategory(category))
                cout << "Category '" << category << "' was added to the category graph.\n";
        }
        else if (c == 2) {
            printBooks(lib.store.books);
        }
        else {
            cout << "Invalid choice.\n";
        }
    }
}

void searchMenu(Library& lib) {
    while (true) {
        cout << "\n--- Search Books ---\n1. By BookID (Hashing)\n2. By Title (Binary Search)\n"
            "3. By Author (Binary Search)\n0. Back\n";
        int c = readInt("Choice: ");
        if (c == 0) return;
        vector<Book> found;
        if (c == 1) {
            int id = readPositive("BookID: ");
            Book* b = searchById(lib.store, id);
            if (b != nullptr) found.push_back(*b);
        }
        else if (c == 2 || c == 3) {
            string q = readLine(c == 2 ? "Title: " : "Author: ");
            vector<int> idx = binarySearchField(lib.store, q, c == 2);
            for (size_t i = 0; i < idx.size(); i++) found.push_back(lib.store.books[idx[i]]);
        }
        else {
            cout << "Invalid choice.\n";
            continue;
        }
        if (found.empty()) cout << "No matching book found.\n";
        else printBooks(found);
    }
}

void borrowMenu(Library& lib) {
    while (true) {
        cout << "\n--- Borrow / Return ---\n1. Borrow a book\n2. Return a book\n"
            "3. View request queue of a book\n0. Back\n";
        int c = readInt("Choice: ");
        if (c == 0) return;
        if (c != 1 && c != 2 && c != 3) {
            cout << "Invalid choice.\n";
            continue;
        }

        int userId = 0;
        if (c != 3) userId = readPositive("UserID: ");
        int bookId = readPositive("BookID: ");
        Book* b = lib.store.findById(bookId);
        if (b == nullptr) {
            cout << "No book with this BookID exists.\n";
            continue;
        }

        if (c == 1) {
            if (b->available) {
                b->available = false;
                b->borrowedBy = userId;
                lib.history.add("BORROW", userId, bookId);
                cout << "Book issued to U" << userId << ".\n";
            }
            else if (b->borrowedBy == userId) {
                cout << "You already have this book.\n";
            }
            else if (lib.queues.contains(bookId, userId)) {
                cout << "You are already in the queue for this book.\n";
            }
            else {
                lib.queues.enqueue(bookId, userId);
                lib.history.add("QUEUED", userId, bookId);
                cout << "Book is not available. U" << userId << " is now at position "
                    << lib.queues.size(bookId) << " in the queue.\n";
            }
        }
        else if (c == 2) {
            if (b->available || b->borrowedBy != userId) {
                cout << "This book is not currently borrowed by U" << userId << ".\n";
                continue;
            }
            lib.history.add("RETURN", userId, bookId);
            cout << "Book returned.\n";
            if (lib.queues.hasWaiting(bookId)) {
                int next = lib.queues.dequeue(bookId);
                b->borrowedBy = next;
                b->available = false;
                lib.history.add("ISSUED", next, bookId);
                cout << "Book automatically issued to U" << next << " from the queue.\n";
            }
            else {
                b->available = true;
                b->borrowedBy = 0;
            }
        }
        else {
            lib.queues.display(bookId);
        }
    }
}

void historyMenu(Library& lib) {
    while (true) {
        cout << "\n--- Borrowing History ---\n1. View history (Linked List)\n"
            "2. Encode history (Huffman)\n3. Decode and verify (Huffman)\n0. Back\n";
        int c = readInt("Choice: ");
        if (c == 0) return;
        if (c == 1) {
            lib.history.display();
        }
        else if (c == 2) {
            if (lib.history.empty()) {
                cout << "History is empty. Nothing to encode.\n";
                continue;
            }
            string text = lib.history.toText();
            string bits = lib.huffman.encode(text);
            lib.encodedBits = bits;
            lib.encodedSource = text;
            lib.hasEncoded = true;
            cout << "Huffman codes:\n";
            lib.huffman.printCodes();
            size_t originalBits = text.size() * 8;
            double saved = 100.0 * (1.0 - (double)bits.size() / (double)originalBits);
            cout << "Original size : " << originalBits << " bits\n";
            cout << "Encoded size  : " << bits.size() << " bits\n";
            cout << "Space saved   : " << fixed << setprecision(2) << saved << "%\n";
            if (bits.size() > 256) cout << "Encoded bits  : " << bits.substr(0, 256) << "... (truncated)\n";
            else cout << "Encoded bits  : " << bits << "\n";
        }
        else if (c == 3) {
            if (!lib.hasEncoded) {
                cout << "Encode the history first (option 2).\n";
                continue;
            }
            string decoded = lib.huffman.decode(lib.encodedBits);
            cout << "Decoded text:\n" << decoded;
            if (decoded == lib.encodedSource) cout << "Verification: MATCH. Decoded text equals the original.\n";
            else cout << "Verification: MISMATCH.\n";
        }
        else {
            cout << "Invalid choice.\n";
        }
    }
}

void graphMenu(Library& lib) {
    while (true) {
        cout << "\n--- Category Graph ---\n1. Add a category\n"
            "2. Add a prerequisite link (A must be read before B)\n"
            "3. BFS traversal from a category\n4. DFS traversal from a category\n0. Back\n";
        int c = readInt("Choice: ");
        if (c == 0) return;
        if (c == 1) {
            string name = readLine("Category name: ");
            if (lib.graph.addCategory(name)) cout << "Category added.\n";
            else cout << "Category already exists.\n";
        }
        else if (c == 2) {
            string from = readLine("Read first (from category): ");
            string to = readLine("Read after (to category): ");
            if (!lib.graph.hasCategory(from) || !lib.graph.hasCategory(to))
                cout << "Both categories must exist first.\n";
            else if (lib.graph.addPrerequisite(from, to))
                cout << "Link added: " << from << " -> " << to << "\n";
            else
                cout << "Link already exists or both categories are the same.\n";
        }
        else if (c == 3 || c == 4) {
            string start = readLine("Starting category: ");
            if (!lib.graph.hasCategory(start)) {
                cout << "Category does not exist.\n";
                continue;
            }
            vector<string> order = (c == 3) ? lib.graph.bfs(start) : lib.graph.dfs(start);
            cout << (c == 3 ? "BFS order: " : "DFS order: ");
            printPath(order);
        }
        else {
            cout << "Invalid choice.\n";
        }
    }
}

void sortMenu(Library& lib) {
    while (true) {
        cout << "\n--- Sort and Display Books ---\n1. By Year (QuickSort)\n"
            "2. By Title (MergeSort)\n3. By Author (HeapSort)\n0. Back\n";
        int c = readInt("Choice: ");
        if (c == 0) return;
        if (c < 1 || c > 3) {
            cout << "Invalid choice.\n";
            continue;
        }
        vector<Book> copy = lib.store.books;
        if (copy.empty()) {
            cout << "No books to sort.\n";
            continue;
        }
        if (c == 1) quickSortByYear(copy, 0, (int)copy.size() - 1);
        else if (c == 2) mergeSortByTitle(copy, 0, (int)copy.size() - 1);
        else heapSortByAuthor(copy);
        printBooks(copy);
    }
}

void loadSampleData(Library& lib) {
    lib.store.addBook(101, "Introduction to Algorithms", "Thomas Cormen", 2009, "Algorithms");
    lib.store.addBook(102, "Discrete Mathematics", "Kenneth Rosen", 2012, "Math");
    lib.store.addBook(103, "C++ Primer", "Stanley Lippman", 2012, "Programming");
    lib.store.addBook(104, "Data Structures and Algorithms in C++", "Mark Weiss", 2013, "DataStructures");
    lib.store.addBook(105, "Database System Concepts", "Abraham Silberschatz", 2019, "Databases");
    lib.store.addBook(106, "Artificial Intelligence", "Stuart Russell", 2020, "AI");
    lib.store.addBook(107, "Algorithms", "Robert Sedgewick", 2011, "Algorithms");
    lib.store.addBook(108, "Calculus", "James Stewart", 2015, "Math");
    lib.store.addBook(109, "Precalculus", "James Stewart", 2012, "Math");

    for (size_t i = 0; i < lib.store.books.size(); i++)
        lib.graph.addCategory(lib.store.books[i].category);

    lib.graph.addPrerequisite("Programming", "DataStructures");
    lib.graph.addPrerequisite("Math", "DataStructures");
    lib.graph.addPrerequisite("DataStructures", "Algorithms");
    lib.graph.addPrerequisite("DataStructures", "Databases");
    lib.graph.addPrerequisite("Algorithms", "AI");
    lib.graph.addPrerequisite("Math", "AI");
}

int main() {
    Library lib;
    loadSampleData(lib);
    while (true) {
        cout << "\n===== UNIVERSITY LIBRARY MANAGEMENT SYSTEM =====\n"
            "1. Book Management\n2. Search Books\n3. Borrow / Return\n"
            "4. Borrowing History\n5. Category Graph\n6. Sort and Display Books\n0. Exit\n";
        int c = readInt("Choice: ");
        switch (c) {
        case 1: bookMenu(lib); break;
        case 2: searchMenu(lib); break;
        case 3: borrowMenu(lib); break;
        case 4: historyMenu(lib); break;
        case 5: graphMenu(lib); break;
        case 6: sortMenu(lib); break;
        case 0:
            cout << "Goodbye.\n";
            return 0;
        default:
            cout << "Invalid choice.\n";
        }
    }
}