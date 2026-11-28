#pragma once
#include <string>
#include <iostream>
using namespace std;

struct HistoryNode {
    int step;
    string action;
    int userId;
    int bookId;
    HistoryNode* next;
};

class History {
    HistoryNode* head;
    HistoryNode* tail;
    int count;

    History(const History&) = delete;
    History& operator=(const History&) = delete;

public:
    History() : head(nullptr), tail(nullptr), count(0) {}

    ~History() {
        while (head != nullptr) {
            HistoryNode* temp = head;
            head = head->next;
            delete temp;
        }
    }

    void add(const string& action, int userId, int bookId) {
        HistoryNode* node = new HistoryNode;
        node->step = ++count;
        node->action = action;
        node->userId = userId;
        node->bookId = bookId;
        node->next = nullptr;
        if (head == nullptr) {
            head = tail = node;
        } else {
            tail->next = node;
            tail = node;
        }
    }

    bool empty() const {
        return head == nullptr;
    }

    void display() const {
        if (head == nullptr) {
            cout << "History is empty.\n";
            return;
        }
        for (HistoryNode* cur = head; cur != nullptr; cur = cur->next)
            cout << "  " << cur->step << ". " << cur->action << " U" << cur->userId << " B" << cur->bookId << "\n";
    }

    string toText() const {
        string text;
        for (HistoryNode* cur = head; cur != nullptr; cur = cur->next)
            text += cur->action + " U" + to_string(cur->userId) + " B" + to_string(cur->bookId) + "\n";
        return text;
    }
};
