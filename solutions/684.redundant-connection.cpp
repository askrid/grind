// @leet imports start
#include "../leetcode.h"
// @leet imports end

// @leet start
struct DSU {
    vector<int> p;

    DSU(int n) : p(vector<int>(n,-1)) {}
    int find(int x) {
        return p[x] < 0 ? x : p[x] = find(p[x]);
    }
    bool unite(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return false;
        if (p[a] > p[b]) swap(a, b);
        if (p[a] == p[b]) p[a]--;
        p[b] = a;
        return true;
    }
};

class Solution {
public:
    vector<int> findRedundantConnection(vector<vector<int>>& edges) {
        // do union find. if the edge does not contribute to merging
        // two nodes, that is the redundant one.
        int n = edges.size(); // number of nodes
        DSU dsu(n+1); // 1-indexed
        for (auto& e : edges) {
            if (!dsu.unite(e[0], e[1]))
                // to move, the source(=e) should be mutable.
                return std::move(e);
        }
        // unreachable
        return {};
    }
};
// @leet end
