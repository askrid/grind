// Maximum flow (Dinic), and minimum cut.
//
// Use when:  things move through limited pipes; or you want the cheapest set
//            of edges that separates s from t (min cut = max flow).
// Residual:  sending f over u->v leaves cap - f, and adds f to the reverse
//            edge v->u. The reverse edge is how a later path undoes a bad
//            earlier choice.
// Dinic:     BFS gives every node its level, then DFS pushes flow only from
//            level to level + 1. Repeat until t is unreachable.
// Cost:      O(V^2 * E), far faster in practice. O(E sqrt(V)) for matching.
#pragma once
#include "../../leetcode.h"

struct MaxFlow {
    struct Edge {
        int to;
        long long cap;  // what still fits
    };
    vector<Edge> edges;     // edge i and its reverse i ^ 1 are neighbors
    vector<vector<int>> g;  // g[u] = ids of the edges leaving u
    vector<int> level, next;

    explicit MaxFlow(int n) : g(n) {}

    void addEdge(int u, int v, long long cap) {
        g[u].push_back(edges.size());
        edges.push_back({v, cap});
        g[v].push_back(edges.size());
        edges.push_back({u, 0});
    }
    long long run(int s, int t) {  // needs s != t
        long long flow = 0;
        while (assignLevels(s, t)) {
            next.assign(g.size(), 0);  // first edge of u not known to be dead
            while (long long f = push(s, t, LLONG_MAX)) flow += f;
        }
        return flow;
    }
    // After run(): the nodes on s's side of a minimum cut.
    bool onSourceSide(int u) const { return level[u] != -1; }

private:
    bool assignLevels(int s, int t) {
        level.assign(g.size(), -1);
        level[s] = 0;
        queue<int> q;
        q.push(s);
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            for (int id : g[u]) {
                auto [v, cap] = edges[id];
                if (cap == 0 || level[v] != -1) continue;
                level[v] = level[u] + 1;
                q.push(v);
            }
        }
        return level[t] != -1;
    }
    long long push(int u, int t, long long limit) {
        if (u == t) return limit;
        for (int& i = next[u]; i < (int)g[u].size(); i++) {
            int id = g[u][i];
            auto [v, cap] = edges[id];
            if (cap == 0 || level[v] != level[u] + 1) continue;
            long long f = push(v, t, min(limit, cap));
            if (f == 0) continue;
            edges[id].cap -= f;
            edges[id ^ 1].cap += f;
            return f;
        }
        return 0;
    }
};
