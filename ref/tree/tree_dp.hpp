// DP on trees: solve the children first, then combine them at the parent.
//
// The usual trick: what you RETURN to the parent differs from what you
// RECORD as an answer. A path returned upward can use only one child; a path
// that peaks at this node can use two.
// Rerooting: when every node should act as the root once, compute one root
// fully, then move the root along each edge in O(1).
// Cost: O(n).
#pragma once
#include "../../leetcode.h"

// 543. Diameter in edges. Returns height upward, records left + right.
int diameterOfBinaryTree(TreeNode* root) {
    int best = 0;
    auto height = [&](auto& self, TreeNode* t) -> int {
        if (!t) return 0;
        int l = self(self, t->left), r = self(self, t->right);
        best = max(best, l + r);
        return 1 + max(l, r);
    };
    height(height, root);
    return best;
}

// 124. Maximum path sum. The same, with values; a negative side is dropped.
int maxPathSum(TreeNode* root) {
    int best = INT_MIN;
    auto down = [&](auto& self, TreeNode* t) -> int {
        if (!t) return 0;
        int l = max(0, self(self, t->left)), r = max(0, self(self, t->right));
        best = max(best, t->val + l + r);
        return t->val + max(l, r);
    };
    down(down, root);
    return best;
}

// 834. For every node, the sum of distances to all other nodes. Moving the
// root from u to its child v: size[v] nodes get closer by 1, n - size[v] get
// farther by 1.
vector<int> sumOfDistances(const vector<vector<int>>& g) {
    int n = g.size();
    vector<int> size(n, 1), dist(n);
    auto down = [&](auto& self, int u, int parent) -> void {
        for (int v : g[u]) {
            if (v == parent) continue;
            self(self, v, u);
            size[u] += size[v];
            dist[u] += dist[v] + size[v];
        }
    };
    auto reroot = [&](auto& self, int u, int parent) -> void {
        for (int v : g[u]) {
            if (v == parent) continue;
            dist[v] = dist[u] - size[v] + (n - size[v]);
            self(self, v, u);
        }
    };
    down(down, 0, -1);  // now only dist[0] is final
    reroot(reroot, 0, -1);
    return dist;
}
