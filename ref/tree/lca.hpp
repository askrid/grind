// Lowest common ancestor.
//
// One query on a binary tree  -> recursion, O(n)
// Many queries on any tree    -> binary lifting, O(n log n) build, O(log n)
//                                per query. Also gives the k-th ancestor.
// Distance: dist(u, v) = depth[u] + depth[v] - 2 * depth[lca(u, v)].
#pragma once
#include "../../leetcode.h"

// 236. Returns p or q if only that one is below t, and the LCA if both are.
// If they show up on different sides, t is where they meet. p and q must be in
// the tree.
TreeNode* lowestCommonAncestor(TreeNode* t, TreeNode* p, TreeNode* q) {
    if (!t || t == p || t == q) return t;
    TreeNode* left = lowestCommonAncestor(t->left, p, q);
    TreeNode* right = lowestCommonAncestor(t->right, p, q);
    if (left && right) return t;
    return left ? left : right;
}

// 1483. up[j][v] = the 2^j-th ancestor of v. Two jumps of 2^(j-1) make one
// jump of 2^j. The root is its own parent, so jumps never leave the tree.
struct BinaryLifting {
    vector<vector<int>> up;
    vector<int> depth;

    BinaryLifting(const vector<vector<int>>& g, int root) : depth(g.size()) {
        int n = g.size(), levels = bit_width(unsigned(n));
        up.assign(levels, vector<int>(n, root));
        vector<int> st{root};
        while (!st.empty()) {
            int u = st.back();
            st.pop_back();
            for (int v : g[u]) {
                if (v == up[0][u]) continue;
                up[0][v] = u;
                depth[v] = depth[u] + 1;
                st.push_back(v);
            }
        }
        for (int j = 1; j < levels; j++)
            for (int v = 0; v < n; v++) up[j][v] = up[j - 1][up[j - 1][v]];
    }

    int kthAncestor(int v, int k) const {  // -1 if above the root
        if (k > depth[v]) return -1;
        for (int j = 0; k >> j; j++)
            if (k >> j & 1) v = up[j][v];
        return v;
    }
    // Bring both to the same depth, then jump together as long as they stay
    // different. That stops right below the LCA.
    int lca(int u, int v) const {
        if (depth[u] < depth[v]) swap(u, v);
        u = kthAncestor(u, depth[u] - depth[v]);
        if (u == v) return u;
        for (int j = (int)up.size() - 1; j >= 0; j--) {
            if (up[j][u] == up[j][v]) continue;
            u = up[j][u];
            v = up[j][v];
        }
        return up[0][u];
    }
};
