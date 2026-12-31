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
        auto find = [&](auto &self, TreeNode *cur) -> TreeNode* {
            if (cur == nullptr)
                return nullptr;
            if (cur == p || cur == q)
                return cur;
            auto l = self(self, cur->left);
            auto r = self(self, cur->right);
            if (l && r) return cur;
            return l ? l : r;
        };
        return find(find, root);
    }
};
// @leet end
