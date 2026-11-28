#pragma once
#include <string>
#include <queue>
#include <map>
#include <vector>
#include <iostream>
using namespace std;

struct HuffNode {
    char ch;
    int freq;
    HuffNode* left;
    HuffNode* right;
    HuffNode(char c, int f) : ch(c), freq(f), left(nullptr), right(nullptr) {}
};

struct HuffCompare {
    bool operator()(HuffNode* a, HuffNode* b) const {
        return a->freq > b->freq;
    }
};

class Huffman {
    HuffNode* root;
    map<char, string> codes;

    Huffman(const Huffman&) = delete;
    Huffman& operator=(const Huffman&) = delete;

    void destroy(HuffNode* node) {
        if (node == nullptr) return;
        destroy(node->left);
        destroy(node->right);
        delete node;
    }

    void assignCodes(HuffNode* node, const string& path) {
        if (node == nullptr) return;
        if (node->left == nullptr && node->right == nullptr) {
            codes[node->ch] = path.empty() ? "0" : path;
            return;
        }
        assignCodes(node->left, path + "0");
        assignCodes(node->right, path + "1");
    }

public:
    Huffman() : root(nullptr) {}

    ~Huffman() {
        destroy(root);
    }

    string encode(const string& text) {
        destroy(root);
        root = nullptr;
        codes.clear();
        if (text.empty()) return "";

        map<char, int> freq;
        for (size_t i = 0; i < text.size(); i++) freq[text[i]]++;

        priority_queue<HuffNode*, vector<HuffNode*>, HuffCompare> pq;
        for (map<char, int>::iterator it = freq.begin(); it != freq.end(); ++it)
            pq.push(new HuffNode(it->first, it->second));

        while (pq.size() > 1) {
            HuffNode* a = pq.top();
            pq.pop();
            HuffNode* b = pq.top();
            pq.pop();
            HuffNode* merged = new HuffNode('\0', a->freq + b->freq);
            merged->left = a;
            merged->right = b;
            pq.push(merged);
        }

        root = pq.top();
        assignCodes(root, "");

        string bits;
        for (size_t i = 0; i < text.size(); i++) bits += codes[text[i]];
        return bits;
    }

    string decode(const string& bits) const {
        string output;
        if (root == nullptr) return output;
        if (root->left == nullptr && root->right == nullptr) {
            for (size_t i = 0; i < bits.size(); i++) output += root->ch;
            return output;
        }
        HuffNode* cur = root;
        for (size_t i = 0; i < bits.size(); i++) {
            cur = (bits[i] == '0') ? cur->left : cur->right;
            if (cur->left == nullptr && cur->right == nullptr) {
                output += cur->ch;
                cur = root;
            }
        }
        return output;
    }

    void printCodes() const {
        for (map<char, string>::const_iterator it = codes.begin(); it != codes.end(); ++it) {
            string label;
            if (it->first == '\n') label = "\\n";
            else if (it->first == ' ') label = "[space]";
            else label = string(1, it->first);
            cout << "  " << label << " -> " << it->second << "\n";
        }
    }
};
