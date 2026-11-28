#pragma once
#include <vector>
#include <string>
#include <queue>
#include <unordered_map>
#include "Book.h"
using namespace std;

class CategoryGraph {
    vector<string> names;
    vector<vector<int> > adj;
    unordered_map<string, int> index;

    void dfsVisit(int u, vector<bool>& visited, vector<string>& order) {
        visited[u] = true;
        order.push_back(names[u]);
        for (size_t i = 0; i < adj[u].size(); i++) {
            int v = adj[u][i];
            if (!visited[v]) dfsVisit(v, visited, order);
        }
    }

public:
    bool hasCategory(const string& name) const {
        return index.find(toLower(name)) != index.end();
    }

    bool addCategory(const string& name) {
        string key = toLower(name);
        if (index.find(key) != index.end()) return false;
        index[key] = (int)names.size();
        names.push_back(name);
        adj.push_back(vector<int>());
        return true;
    }

    bool addPrerequisite(const string& from, const string& to) {
        if (!hasCategory(from) || !hasCategory(to)) return false;
        int u = index[toLower(from)];
        int v = index[toLower(to)];
        if (u == v) return false;
        for (size_t i = 0; i < adj[u].size(); i++)
            if (adj[u][i] == v) return false;
        adj[u].push_back(v);
        return true;
    }

    vector<string> bfs(const string& start) {
        vector<string> order;
        if (!hasCategory(start)) return order;
        vector<bool> visited(names.size(), false);
        queue<int> q;
        int s = index[toLower(start)];
        visited[s] = true;
        q.push(s);
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            order.push_back(names[u]);
            for (size_t i = 0; i < adj[u].size(); i++) {
                int v = adj[u][i];
                if (!visited[v]) {
                    visited[v] = true;
                    q.push(v);
                }
            }
        }
        return order;
    }

    vector<string> dfs(const string& start) {
        vector<string> order;
        if (!hasCategory(start)) return order;
        vector<bool> visited(names.size(), false);
        dfsVisit(index[toLower(start)], visited, order);
        return order;
    }
};
