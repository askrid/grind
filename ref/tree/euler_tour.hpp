// Euler tour: number nodes in DFS order, so every subtree is one range.
//
// Subtree of v = positions [in[v], out[v]).
// Use when:  updates or queries on whole subtrees. Put the node values into a
//            Fenwick or segment tree at position in[v]; "sum of the subtree"
//            becomes sum(in[v], out[v]).
// Also:      u is an ancestor of v iff v's position is inside u's range.
// Cost:      O(n). Recursive: for a path of 10^5+ nodes, use a stack instead.
#pragma once
#include "../../leetcode.h"

struct EulerTour {
    vector<int> in, out;

    EulerTour(const vector<vector<int>>& g, int root)
        : in(g.size()), out(g.size()) {
        int timer = 0;
        auto dfs = [&](auto& self, int u, int parent) -> void {
            in[u] = timer++;
            for (int v : g[u])
                if (v != parent) self(self, v, u);
            out[u] = timer;
        };
        dfs(dfs, root, -1);
    }
    bool isAncestor(int u, int v) const {  // a node is its own ancestor
        return in[u] <= in[v] && in[v] < out[u];
    }
};
