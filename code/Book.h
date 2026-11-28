#pragma once
#include <string>
#include <vector>
#include <unordered_map>
#include <algorithm>
#include <cctype>
using namespace std;

inline string toLower(string s) {
    for (size_t i = 0; i < s.size(); i++)
        s[i] = (char)tolower((unsigned char)s[i]);
    return s;
}

struct Book {
    int id;
    string title;
    string author;
    int year;
    string category;
    bool available;
    int borrowedBy;
};

class BookStore {
public:
    vector<Book> books;
    unordered_map<int, int> idIndex;

    bool addBook(int id, const string& title, const string& author, int year, const string& category) {
        if (idIndex.find(id) != idIndex.end()) return false;
        Book b;
        b.id = id;
        b.title = title;
        b.author = author;
        b.year = year;
        b.category = category;
        b.available = true;
        b.borrowedBy = 0;
        books.push_back(b);
        idIndex[id] = (int)books.size() - 1;
        return true;
    }

    Book* findById(int id) {
        unordered_map<int, int>::iterator it = idIndex.find(id);
        if (it == idIndex.end()) return nullptr;
        return &books[it->second];
    }
};
