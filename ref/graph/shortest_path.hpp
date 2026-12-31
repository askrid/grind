// Shortest paths. Pick by edge weights and by what you need:
//
// all equal                 BFS (traversal.hpp)   O(V + E)
// 0 or 1                    0-1 BFS               O(V + E)
// non-negative              Dijkstra              O((V + E) log V)
// negative allowed          Bellman-Ford          O(V * E)
// at most k edges           Bellman-Ford, k rounds
// all pairs, V <= ~400      Floyd-Warshall        O(V^3)
//
// To print the path, store parent[v] = u whenever you improve dist[v].
#pragma once
#include "../../leetcode.h"
#include "../structures/heap.hpp"

const long long INF = LLONG_MAX / 4;  // INF + INF still fits
using WeightedGraph = vector<vector<pair<int, int>>>;  // g[u] = {(v, w)}
using EdgeList = vector<array<int, 3>>;                // {u, v, w}

// 743. The closest unfinished node is final: any other way to it would leave
// the finished set through a node at least as far, and weights only add. That
// argument is exactly what a negative edge breaks.
// Lazy deletion: improving a node pushes a second entry; skip the stale one.
vector<long long> dijkstra(const WeightedGraph& g, int s) {
    vector<long long> dist(g.size(), INF);
    priority_queue<pair<long long, int>, vector<pair<long long, int>>,
                   greater<>> pq;
    dist[s] = 0;
    pq.push({0, s});
    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();
        if (d > dist[u]) continue;  // stale
        for (auto [v, w] : g[u]) {
            if (d + w >= dist[v]) continue;
            dist[v] = d + w;
            pq.push({dist[v], v});
        }
    }
    return dist;
}

// The same with decrease-key: every node is in the heap at most once.
vector<long long> dijkstraIndexed(const WeightedGraph& g, int s) {
    vector<long long> dist(g.size(), INF);
    IndexedHeap heap(g.size());
    dist[s] = 0;
    heap.push(s, 0);
    while (!heap.empty()) {
        int u = heap.pop();
        for (auto [v, w] : g[u]) {
            if (dist[u] + w >= dist[v]) continue;
            dist[v] = dist[u] + w;
            if (heap.contains(v)) heap.decreaseKey(v, dist[v]);
            else heap.push(v, dist[v]);
        }
    }
    return dist;
}

// Weights 0 or 1. The deque stays sorted by distance if a 0-edge goes to the
// front and a 1-edge to the back.
vector<long long> zeroOneBfs(const WeightedGraph& g, int s) {
    vector<long long> dist(g.size(), INF);
    deque<int> dq{s};
    dist[s] = 0;
    while (!dq.empty()) {
        int u = dq.front();
        dq.pop_front();
        for (auto [v, w] : g[u]) {
            if (dist[u] + w >= dist[v]) continue;
            dist[v] = dist[u] + w;
            if (w == 0) dq.push_front(v);
            else dq.push_back(v);
        }
    }
    return dist;
}

// Relax every edge, round after round. After round i, all shortest paths with
// at most i edges are right, and a simple path has at most n - 1 edges. So an
// improvement in round n means a negative cycle reachable from s: nullopt.
optional<vector<long long>> bellmanFord(int n, const EdgeList& edges, int s) {
    vector<long long> dist(n, INF);
    dist[s] = 0;
    for (int round = 1; round <= n; round++) {
        bool changed = false;
        for (auto [u, v, w] : edges) {
            if (dist[u] == INF || dist[u] + w >= dist[v]) continue;
            dist[v] = dist[u] + w;
            changed = true;
        }
        if (!changed) return dist;
    }
    return nullopt;
}

// 787. Cheapest path with at most k edges, INF if none. Read from a copy of
// the last round, otherwise one round could chain several edges.
long long cheapestWithinK(int n, const EdgeList& edges, int s, int t, int k) {
    vector<long long> dist(n, INF);
    dist[s] = 0;
    for (int round = 0; round < k; round++) {
        auto prev = dist;
        for (auto [u, v, w] : edges)
            if (prev[u] != INF) dist[v] = min(dist[v], prev[u] + w);
    }
    return dist[t];
}

// d[i][j] = edge weight, INF if none, 0 on the diagonal; becomes all-pairs
// distances. After step k, d uses only nodes 0..k in between, which is why k
// must be the OUTER loop. A negative d[i][i] afterwards = negative cycle.
void floydWarshall(vector<vector<long long>>& d) {
    int n = d.size();
    for (int k = 0; k < n; k++)
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++)
                if (d[i][k] != INF && d[k][j] != INF)
                    d[i][j] = min(d[i][j], d[i][k] + d[k][j]);
}
