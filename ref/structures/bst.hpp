// Binary search tree (a set of ints): insert, erase, search, predecessor.
//
// Invariant:  everything on the left < node < everything on the right, so an
//             inorder walk is sorted.
// Cost:       O(height): O(log n) for random insert order, but O(n) for sorted
//             input, where the tree becomes a list. treap.hpp fixes that.
// Pattern:    insert and erase return the new root of the subtree, so the
//             caller writes `t->left = insert(t->left, key)`.
#pragma once
#include "../../leetcode.h"

struct BST {
    struct Node {
        int key;
        Node *left = nullptr, *right = nullptr;
    };
    Node* root = nullptr;

    BST() = default;
    BST(const BST&) = delete;
    ~BST() { destroy(root); }

    void insert(int key) { root = insert(root, key); }
    void erase(int key) { root = erase(root, key); }

    bool contains(int key) const {
        Node* t = root;
        while (t && t->key != key) t = key < t->key ? t->left : t->right;
        return t;
    }
    // Largest key < x. Every time we go right, the node is the best so far.
    optional<int> lower(int x) const {
        optional<int> best;
        for (Node* t = root; t;) {
            if (t->key < x) {
                best = t->key;
                t = t->right;
            } else {
                t = t->left;
            }
        }
        return best;
    }
    vector<int> inorder() const {
        vector<int> out;
        auto dfs = [&](auto& self, Node* t) -> void {
            if (!t) return;
            self(self, t->left);
            out.push_back(t->key);
            self(self, t->right);
        };
        dfs(dfs, root);
        return out;
    }

private:
    Node* insert(Node* t, int key) {
        if (!t) return new Node{key};
        if (key < t->key) t->left = insert(t->left, key);
        else if (key > t->key) t->right = insert(t->right, key);
        return t;
    }
    // At most one child: put the child in its place. Two children: copy the
    // successor (leftmost of the right subtree) here, then erase it there; it
    // has no left child, so that is the easy case.
    Node* erase(Node* t, int key) {
        if (!t) return nullptr;
        if (key < t->key) {
            t->left = erase(t->left, key);
        } else if (key > t->key) {
            t->right = erase(t->right, key);
        } else if (t->left && t->right) {
            Node* next = t->right;
            while (next->left) next = next->left;
            t->key = next->key;
            t->right = erase(t->right, next->key);
        } else {
            Node* child = t->left ? t->left : t->right;
            delete t;
            return child;
        }
        return t;
    }
    void destroy(Node* t) {
        if (!t) return;
        destroy(t->left);
        destroy(t->right);
        delete t;
    }
};
