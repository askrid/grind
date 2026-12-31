// Topological sort: order the nodes of a DAG so that every edge goes forward.
//
// Kahn (BFS):  repeatedly take a node with no remaining incoming edges. If
//              some nodes never get there, they are on or behind a cycle.
//              With a min-heap instead of a queue: the lexicographically
//              smallest order. Level by level: the number of rounds.
// DFS:         a node is finished after everything it reaches, so the reverse
//              finishing order works. An edge to a node still on the current
//              path is a cycle. Recursion can be V deep.
// DP on a DAG: process nodes in this order; every predecessor is done first.
// Cost:        O(V + E).
#pragma once
#include "../../leetcode.h"

// 210. Empty if there is a cycle.
vector<int> kahn(const vector<vector<int>>& g) {
    int n = g.size();
    vector<int> indeg(n), order;
    for (auto& next : g)
        for (int v : next) indeg[v]++;
    for (int u = 0; u < n; u++)
        if (indeg[u] == 0) order.push_back(u);
    for (int i = 0; i < (int)order.size(); i++)  // order doubles as the queue
        for (int v : g[order[i]])
            if (--indeg[v] == 0) order.push_back(v);
    if ((int)order.size() < n) return {};
    return order;
}

vector<int> dfsTopologicalSort(const vector<vector<int>>& g) {
    enum { NEW, ON_PATH, DONE };
    int n = g.size();
    vector<int> state(n, NEW), order;
    auto dfs = [&](auto& self, int u) -> bool {  // false on a cycle
        state[u] = ON_PATH;
        for (int v : g[u]) {
            if (state[v] == ON_PATH) return false;
            if (state[v] == NEW && !self(self, v)) return false;
        }
        state[u] = DONE;
        order.push_back(u);
        return true;
    };
    for (int u = 0; u < n; u++)
        if (state[u] == NEW && !dfs(dfs, u)) return {};
    ranges::reverse(order);
    return order;
}

// Longest path in a DAG, counted in nodes (1136: the number of semesters).
// Needs a DAG.
int longestPath(const vector<vector<int>>& g) {
    vector<int> len(g.size(), 1);  // longest path ending at v
    for (int u : kahn(g))
        for (int v : g[u]) len[v] = max(len[v], len[u] + 1);
    return ranges::max(len);
}
