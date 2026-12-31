// Binary tree traversals without recursion.
//
// Recursive versions differ only in where you visit the node:
//   preorder   node, left, right     copy or serialize a tree
//   inorder    left, node, right     sorted order in a BST
//   postorder  left, right, node     when children must be done first
// Cost: O(n) time, O(height) stack; Morris uses O(1) extra space.
#pragma once
#include "../../leetcode.h"

// 144. Push right first, so left is popped first.
vector<int> preorder(TreeNode* root) {
    vector<int> res;
    vector<TreeNode*> st{root};
    while (!st.empty()) {
        TreeNode* t = st.back();
        st.pop_back();
        if (!t) continue;
        res.push_back(t->val);
        st.push_back(t->right);
        st.push_back(t->left);
    }
    return res;
}

// 94. The stack holds nodes whose left side is in progress.
vector<int> inorder(TreeNode* root) {
    vector<int> res;
    vector<TreeNode*> st;
    TreeNode* t = root;
    while (t || !st.empty()) {
        while (t) {
            st.push_back(t);
            t = t->left;
        }
        t = st.back();
        st.pop_back();
        res.push_back(t->val);
        t = t->right;
    }
    return res;
}

// 145. Preorder with the children swapped (node, right, left) is exactly
// postorder backwards.
vector<int> postorder(TreeNode* root) {
    vector<int> res;
    vector<TreeNode*> st{root};
    while (!st.empty()) {
        TreeNode* t = st.back();
        st.pop_back();
        if (!t) continue;
        res.push_back(t->val);
        st.push_back(t->left);
        st.push_back(t->right);
    }
    ranges::reverse(res);
    return res;
}

// 102. Level by level: the queue size at the start is the size of the level.
vector<vector<int>> levelOrder(TreeNode* root) {
    vector<vector<int>> res;
    queue<TreeNode*> q;
    if (root) q.push(root);
    while (!q.empty()) {
        vector<int> level;
        for (int left = q.size(); left > 0; left--) {
            TreeNode* t = q.front();
            q.pop();
            level.push_back(t->val);
            if (t->left) q.push(t->left);
            if (t->right) q.push(t->right);
        }
        res.push_back(std::move(level));
    }
    return res;
}

// Morris inorder, O(1) space. Before going left, link the inorder predecessor
// back to t. Arriving over that link means the left side is done: remove it.
vector<int> morrisInorder(TreeNode* t) {
    vector<int> res;
    while (t) {
        if (t->left) {
            TreeNode* pred = t->left;
            while (pred->right && pred->right != t) pred = pred->right;
            if (!pred->right) {
                pred->right = t;
                t = t->left;
                continue;
            }
            pred->right = nullptr;
        }
        res.push_back(t->val);
        t = t->right;
    }
    return res;
}
