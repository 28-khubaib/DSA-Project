#pragma once
#include "Book.h"

inline int partitionByYear(vector<Book>& a, int low, int high) {
    int mid = low + (high - low) / 2;
    swap(a[mid], a[high]);
    int pivot = a[high].year;
    int i = low - 1;
    for (int j = low; j < high; j++) {
        if (a[j].year <= pivot) {
            i++;
            swap(a[i], a[j]);
        }
    }
    swap(a[i + 1], a[high]);
    return i + 1;
}

inline void quickSortByYear(vector<Book>& a, int low, int high) {
    if (low < high) {
        int p = partitionByYear(a, low, high);
        quickSortByYear(a, low, p - 1);
        quickSortByYear(a, p + 1, high);
    }
}

inline void mergeByTitle(vector<Book>& a, int left, int mid, int right) {
    vector<Book> temp;
    int i = left, j = mid + 1;
    while (i <= mid && j <= right) {
        if (toLower(a[i].title) <= toLower(a[j].title))
            temp.push_back(a[i++]);
        else
            temp.push_back(a[j++]);
    }
    while (i <= mid) temp.push_back(a[i++]);
    while (j <= right) temp.push_back(a[j++]);
    for (size_t k = 0; k < temp.size(); k++)
        a[left + k] = temp[k];
}

inline void mergeSortByTitle(vector<Book>& a, int left, int right) {
    if (left >= right) return;
    int mid = left + (right - left) / 2;
    mergeSortByTitle(a, left, mid);
    mergeSortByTitle(a, mid + 1, right);
    mergeByTitle(a, left, mid, right);
}

inline void heapifyByAuthor(vector<Book>& a, int n, int i) {
    while (true) {
        int largest = i;
        int l = 2 * i + 1;
        int r = 2 * i + 2;
        if (l < n && toLower(a[l].author) > toLower(a[largest].author)) largest = l;
        if (r < n && toLower(a[r].author) > toLower(a[largest].author)) largest = r;
        if (largest == i) break;
        swap(a[i], a[largest]);
        i = largest;
    }
}

inline void heapSortByAuthor(vector<Book>& a) {
    int n = (int)a.size();
    for (int i = n / 2 - 1; i >= 0; i--)
        heapifyByAuthor(a, n, i);
    for (int i = n - 1; i > 0; i--) {
        swap(a[0], a[i]);
        heapifyByAuthor(a, i, 0);
    }
}
