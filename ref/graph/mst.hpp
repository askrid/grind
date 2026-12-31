// Minimum spanning tree.
//
// Cut property: split the nodes in two groups any way you like; the lightest
// edge between the groups is in some MST. Both algorithms just pick the
// groups differently:
//   Kruskal  edges by weight, skip those inside one component. O(E log E)
//   Prim     grow one tree, always add the lightest edge leaving it.
//            With a heap O(E log V), with an array O(V^2).
// Sparse graph: Kruskal or heap Prim. Complete graph (1584, points): array
// Prim, because O(V^2) beats sorting V^2 edges.
#pragma once
#include "../../leetcode.h"
#include "../structures/dsu.hpp"

// 1135. Total weight, -1 if not connected. Edges are {u, v, w}.
long long kruskal(int n, vector<array<int, 3>> edges) {
    ranges::sort(edges, {}, [](auto& e) { return e[2]; });
    DSU dsu(n);
    long long total = 0;
    int used = 0;
    for (auto [u, v, w] : edges) {
        if (!dsu.unite(u, v)) continue;  // would close a cycle
        total += w;
        used++;
    }
    return used == n - 1 ? total : -1;
}

// g[u] = {(v, w)}. Like Dijkstra, but the key is the edge, not the distance.
long long primHeap(const vector<vector<pair<int, int>>>& g) {
    vector<bool> inTree(g.size());
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> pq;
    pq.push({0, 0});  // {weight, node}
    long long total = 0;
    size_t used = 0;
    while (!pq.empty()) {
        auto [w, u] = pq.top();
        pq.pop();
        if (inTree[u]) continue;  // stale
        inTree[u] = true;
        total += w;
        used++;
        for (auto [v, wv] : g[u])
            if (!inTree[v]) pq.push({wv, v});
    }
    return used == g.size() ? total : -1;
}

// 1584. Complete graph on points with Manhattan distance.
long long primDense(const vector<vector<int>>& points) {
    int n = points.size();
    vector<int> best(n, INT_MAX);  // lightest edge from the tree to v
    vector<bool> inTree(n);
    best[0] = 0;
    long long total = 0;
    for (int step = 0; step < n; step++) {
        int u = -1;
        for (int v = 0; v < n; v++)
            if (!inTree[v] && (u == -1 || best[v] < best[u])) u = v;
        inTree[u] = true;
        total += best[u];
        for (int v = 0; v < n; v++) {
            int d = abs(points[u][0] - points[v][0]) +
                    abs(points[u][1] - points[v][1]);
            if (!inTree[v]) best[v] = min(best[v], d);
        }
    }
    return total;
}
