// Tarjan's low-link: strongly connected components, bridges, cut vertices.
//
// disc[u] = when DFS first reached u.
// low[u]  = the earliest disc reachable from u's subtree with one extra edge.
// If a subtree can't reach above its own top, it hangs on by that point:
//   directed    low[u] == disc[u]   u is the top of a strongly connected comp.
//   undirected  low[v] >  disc[u]   edge u-v is a bridge
//               low[v] >= disc[u]   u is a cut vertex (the DFS root is one iff
//                                   it has two or more DFS children)
// Cost: O(V + E). Recursion can be V deep.
#pragma once
#include "../../leetcode.h"

// Directed graph: comp[u] = component id. Ids come out in reverse topological
// order: an edge between components goes from a higher id to a lower one.
vector<int> stronglyConnected(const vector<vector<int>>& g) {
    int n = g.size(), timer = 0, count = 0;
    vector<int> disc(n, -1), low(n), comp(n, -1), st;
    auto dfs = [&](auto& self, int u) -> void {
        disc[u] = low[u] = timer++;
        st.push_back(u);
        for (int v : g[u]) {
            if (disc[v] == -1) {
                self(self, v);
                low[u] = min(low[u], low[v]);
            } else if (comp[v] == -1) {  // still on the stack
                low[u] = min(low[u], disc[v]);
            }
        }
        if (low[u] != disc[u]) return;
        while (comp[u] == -1) {  // u's component is everything above u
            comp[st.back()] = count;
            st.pop_back();
        }
        count++;
    };
    for (int u = 0; u < n; u++)
        if (disc[u] == -1) dfs(dfs, u);
    return comp;
}

struct WeakPoints {
    vector<pair<int, int>> bridges;  // edges that disconnect when removed
    vector<int> cutVertices;         // nodes that do
};

// 1192. Undirected graph. Skip the edge we came by using its id, not the
// parent node: with two parallel edges, neither is a bridge.
WeakPoints weakPoints(int n, const vector<pair<int, int>>& edges) {
    vector<vector<pair<int, int>>> g(n);  // {neighbor, edge id}
    for (int id = 0; id < (int)edges.size(); id++) {
        auto [u, v] = edges[id];
        g[u].push_back({v, id});
        g[v].push_back({u, id});
    }
    WeakPoints res;
    int timer = 0;
    vector<int> disc(n, -1), low(n);
    auto dfs = [&](auto& self, int u, int fromId) -> void {
        disc[u] = low[u] = timer++;
        int children = 0;
        bool cut = false;
        for (auto [v, id] : g[u]) {
            if (id == fromId) continue;
            if (disc[v] != -1) {
                low[u] = min(low[u], disc[v]);
                continue;
            }
            children++;
            self(self, v, id);
            low[u] = min(low[u], low[v]);
            if (low[v] > disc[u]) res.bridges.push_back({u, v});
            if (low[v] >= disc[u]) cut = true;
        }
        bool isRoot = fromId == -1;
        if (isRoot ? children >= 2 : cut) res.cutVertices.push_back(u);
    };
    for (int u = 0; u < n; u++)
        if (disc[u] == -1) dfs(dfs, u, -1);
    return res;
}
