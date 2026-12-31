// @leet imports start
#include "../leetcode.h"
// @leet imports end

// @leet start
struct DSU {
    vector<int> par;
    DSU(int n): par(vector<int>(n, -1)) {}
    int find(int x) {
        // recursive path compression
        return par[x] < 0 ? x : par[x] = find(par[x]);
    }
    bool unite(int x, int y) {
        x = find(x), y = find(y);
        if (x == y) return false;
        if (par[x] > par[y]) swap(x, y);
        par[x] += par[y]; // rank by size
        par[y] = x;
        return true;
    }
};

class Solution {
public:
    int minimumCost(int n, vector<vector<int>>& connections) {
        // undirected weighted graph
        // with edges array
        // -> kruskal algorithm
        // if adj. array is given, prim will be better.
        // time complexity: O(ElogE)
        // space complexity: O(N)
        // We use DSU to check cycle
        sort(connections.begin(), connections.end(), [](const auto& a, const auto& b) {
            return a[2] < b[2];
        });
        DSU dsu(n+1);
        int total = 0, linked = 0;
        for (const auto& edge : connections) {
            int u = edge[0], v = edge[1], w = edge[2];
            if (dsu.unite(u,v)) {
                total += w;
                linked++;
            }
        }
        return (linked == n-1) ? total : -1;
    }
};
// @leet end
