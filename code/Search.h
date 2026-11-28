#pragma once
#include "Book.h"

inline Book* searchById(BookStore& store, int id) {
    return store.findById(id);
}

inline vector<pair<string, int> > buildSortedKeys(const BookStore& store, bool byTitle) {
    vector<pair<string, int> > keys;
    for (size_t i = 0; i < store.books.size(); i++) {
        string k = byTitle ? store.books[i].title : store.books[i].author;
        keys.push_back(make_pair(toLower(k), (int)i));
    }
    sort(keys.begin(), keys.end());
    return keys;
}

inline vector<int> binarySearchField(const BookStore& store, const string& query, bool byTitle) {
    vector<pair<string, int> > keys = buildSortedKeys(store, byTitle);
    string q = toLower(query);
    int low = 0, high = (int)keys.size() - 1, first = -1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (keys[mid].first == q) {
            first = mid;
            high = mid - 1;
        } else if (keys[mid].first < q) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    vector<int> result;
    if (first == -1) return result;
    for (size_t i = first; i < keys.size() && keys[i].first == q; i++)
        result.push_back(keys[i].second);
    return result;
}
