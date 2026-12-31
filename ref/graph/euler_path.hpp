// Euler path: use every edge exactly once (332. Reconstruct Itinerary).
//
// Exists (directed) iff all edges are connected and, for every node,
//   in == out                      -> a cycle, start anywhere
//   except out == in + 1 at start
//   and    in == out + 1 at end    -> a path
// Undirected: 0 or 2 nodes with odd degree.
// Hierholzer: walk until stuck. A node with no edges left is the END of what
// is missing, so append it and back up; the answer comes out reversed.
// Cost: O(E), plus sorting if you want the lexicographically smallest path.
#pragma once
#include "../../leetcode.h"

// Directed edges, starting at s. The smallest such path, or empty if none.
vector<int> eulerPath(int n, const vector<pair<int, int>>& edges, int s) {
    vector<vector<int>> g(n);
    for (auto [u, v] : edges) g[u].push_back(v);
    for (auto& next : g) ranges::sort(next, greater<>());  // smallest at back
    vector<int> st{s}, path;
    while (!st.empty()) {
        int u = st.back();
        if (g[u].empty()) {
            path.push_back(u);
            st.pop_back();
        } else {
            st.push_back(g[u].back());
            g[u].pop_back();
        }
    }
    ranges::reverse(path);

    // Backing up assumes an Euler path exists, so check the result.
    if (path.size() != edges.size() + 1) return {};
    multiset<pair<int, int>> left(edges.begin(), edges.end());
    for (size_t i = 0; i + 1 < path.size(); i++) {
        auto it = left.find({path[i], path[i + 1]});
        if (it == left.end()) return {};
        left.erase(it);
    }
    return path;
}
