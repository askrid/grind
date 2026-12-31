// @leet imports start
#include "../leetcode.h"
// @leet imports end

// @leet start
/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode(int x) : val(x), left(NULL), right(NULL) {}
 * };
 */

class Solution {
public:
    TreeNode* lowestCommonAncestor(TreeNode* root, TreeNode* p, TreeNode* q) {
        unordered_map<TreeNode*,TreeNode*> parent;
        vector<TreeNode*> st{root};
        while (!st.empty() && (!parent[p] || !parent[q])) { // early stop when p and q reached
            auto cur = st.back(); st.pop_back();
            if (cur->left) { parent[cur->left]=cur; st.push_back(cur->left); }
            if (cur->right) { parent[cur->right]=cur; st.push_back(cur->right); }
        }
        unordered_set<TreeNode*> ancestors; // of p
        for (; p; p = parent[p]) ancestors.insert(p);
        while (ancestors.find(q) == ancestors.end())
            q = parent[q];
        return q;
    }
};
// @leet end
