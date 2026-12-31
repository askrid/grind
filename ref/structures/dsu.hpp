// Disjoint set union (union-find), plus weighted and rollback versions.
//
// Use when:   edges only get ADDED and you ask "are a and b connected?".
//             Kruskal, cycle detection, merging groups.
// Layout:     p[x] = parent, or -(component size) if x is a root.
// Cost:       O(alpha(n)) amortized, practically constant, thanks to both
//             union by size and path compression.
// Recursion:  find() is at most log2(n) deep. A node only gets deeper when its
//             tree joins one at least as large, which doubles its size.
#pragma once
#include "../../leetcode.h"

struct DSU {
    vector<int> p;

    explicit DSU(int n) : p(n, -1) {}

    int find(int x) { return p[x] < 0 ? x : p[x] = find(p[x]); }
    int size(int x) { return -p[find(x)]; }
    bool unite(int a, int b) {  // false if already connected
        a = find(a), b = find(b);
        if (a == b) return false;
        if (p[a] > p[b]) swap(a, b);  // a = larger one (more negative)
        p[a] += p[b];
        p[b] = a;
        return true;
    }
};

// Also knows the differences between values in a component: 399 Evaluate
// Division (ratios instead of differences), or "do these facts contradict?".
// off[x] = val[x] - val[p[x]]; after find(x), p[x] is the root.
struct WeightedDSU {
    vector<int> p;
    vector<long long> off;

    explicit WeightedDSU(int n) : p(n, -1), off(n) {}

    int find(int x) {
        if (p[x] < 0) return x;
        int root = find(p[x]);  // now off[p[x]] is relative to the root
        off[x] += off[p[x]];
        return p[x] = root;
    }
    // Adds the fact val[b] - val[a] = d. False if it contradicts.
    bool unite(int a, int b, long long d) {
        int ra = find(a), rb = find(b);
        if (ra == rb) return off[b] - off[a] == d;
        long long w = off[a] + d - off[b];  // val[rb] - val[ra]
        if (p[ra] > p[rb]) {
            swap(ra, rb);
            w = -w;
        }
        p[ra] += p[rb];
        p[rb] = ra;
        off[rb] = w;
        return true;
    }
    // val[b] - val[a], if the facts so far determine it.
    optional<long long> diff(int a, int b) {
        if (find(a) != find(b)) return nullopt;
        return off[b] - off[a];
    }
};

// Can undo unites, last one first (offline problems where edges disappear).
// No path compression: it rewrites many parents, which is costly to undo.
// Union by size alone still gives O(log n).
struct RollbackDSU {
    vector<int> p;
    vector<pair<int, int>> history;  // {root that got attached, its old p}

    explicit RollbackDSU(int n) : p(n, -1) {}

    int find(int x) const {
        while (p[x] >= 0) x = p[x];
        return x;
    }
    int size(int x) const { return -p[find(x)]; }
    bool unite(int a, int b) {
        a = find(a), b = find(b);
        if (a == b) return false;  // nothing recorded, nothing to undo
        if (p[a] > p[b]) swap(a, b);
        history.push_back({b, p[b]});
        p[a] += p[b];
        p[b] = a;
        return true;
    }
    int snapshot() const { return history.size(); }
    void rollback(int snap) {  // back to the state at snapshot()
        while ((int)history.size() > snap) {
            auto [b, old] = history.back();
            history.pop_back();
            p[p[b]] -= old;
            p[b] = old;
        }
    }
};
