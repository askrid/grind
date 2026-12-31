// Building binary trees: from two traversals, and from a serialized string.
//
// One traversal is ambiguous unless it also records the null children.
// Preorder + inorder works (distinct values): preorder gives the root, its
// position in inorder tells which nodes are on which side.
#pragma once
#include "../../leetcode.h"

// 105. O(n): look positions up in a map instead of searching each time.
TreeNode* buildTree(const vector<int>& pre, const vector<int>& in) {
    unordered_map<int, int> pos;
    for (int i = 0; i < (int)in.size(); i++) pos[in[i]] = i;
    int next = 0;  // next root in preorder
    auto build = [&](auto& self, int l, int r) -> TreeNode* {  // in[l, r)
        if (l == r) return nullptr;
        TreeNode* t = new TreeNode(pre[next++]);
        int mid = pos[t->val];
        t->left = self(self, l, mid);  // left first: preorder lists it first
        t->right = self(self, mid + 1, r);
        return t;
    };
    return build(build, 0, in.size());
}

// 297. Preorder with "#" for null, values separated by spaces.
string serialize(TreeNode* t) {
    if (!t) return "# ";
    return to_string(t->val) + " " + serialize(t->left) + serialize(t->right);
}

TreeNode* deserialize(istringstream& in) {
    string token;
    in >> token;
    if (token == "#") return nullptr;
    TreeNode* t = new TreeNode(stoi(token));
    t->left = deserialize(in);
    t->right = deserialize(in);
    return t;
}

TreeNode* deserialize(const string& s) {
    istringstream in(s);
    return deserialize(in);
}
