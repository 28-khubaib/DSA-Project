#pragma once
#include <queue>
#include <unordered_map>
#include <iostream>
using namespace std;

class RequestQueues {
    unordered_map<int, queue<int> > waiting;

public:
    void enqueue(int bookId, int userId) {
        waiting[bookId].push(userId);
    }

    bool hasWaiting(int bookId) {
        unordered_map<int, queue<int> >::iterator it = waiting.find(bookId);
        return it != waiting.end() && !it->second.empty();
    }

    int dequeue(int bookId) {
        int userId = waiting[bookId].front();
        waiting[bookId].pop();
        return userId;
    }

    int size(int bookId) {
        unordered_map<int, queue<int> >::iterator it = waiting.find(bookId);
        if (it == waiting.end()) return 0;
        return (int)it->second.size();
    }

    bool contains(int bookId, int userId) {
        unordered_map<int, queue<int> >::iterator it = waiting.find(bookId);
        if (it == waiting.end()) return false;
        queue<int> copy = it->second;
        while (!copy.empty()) {
            if (copy.front() == userId) return true;
            copy.pop();
        }
        return false;
    }

    void display(int bookId) {
        unordered_map<int, queue<int> >::iterator it = waiting.find(bookId);
        if (it == waiting.end() || it->second.empty()) {
            cout << "No one is waiting for this book.\n";
            return;
        }
        queue<int> copy = it->second;
        int position = 1;
        cout << "Request queue (front to back):\n";
        while (!copy.empty()) {
            cout << "  " << position << ". User U" << copy.front() << "\n";
            copy.pop();
            position++;
        }
    }
};
