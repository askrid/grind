// Treap: a balanced BST with k-th element and rank. A multiset of ints.
//
// Invariants: BST by key, max-heap by a random priority.
// Balance:    the shape is that of a BST built in priority order, which is a
//             random insert order. So the expected height is O(log n), whatever
//             order the keys arrive in.
// Everything is split and merge, O(log n) expected each:
//   split(t, key)  ->  {keys < key, keys >= key}
//   merge(a, b)        needs every key of a <= every key of b
// Split by size instead of key and it becomes a sequence with O(log n) insert,
// cut and paste anywhere.
#pragma once
#include "../../leetcode.h"

struct Treap {
    struct Node {
        int key;
        unsigned pri;
        int size = 1;
        Node *left = nullptr, *right = nullptr;
    };
    Node* root = nullptr;
    mt19937 rng{1};

    Treap() = default;
    Treap(const Treap&) = delete;
    ~Treap() { destroy(root); }

    int size() const { return size(root); }

    void insert(int key) {
        auto [a, b] = split(root, key);
        root = merge(merge(a, new Node{key, (unsigned)rng()}), b);
    }
    bool erase(int key) {  // removes one copy; needs key < INT_MAX
        auto [a, rest] = split(root, key);
        auto [equal, b] = split(rest, key + 1);
        bool found = equal;
        if (found) {  // drop the root of `equal`
            Node* old = equal;
            equal = merge(old->left, old->right);
            delete old;
        }
        root = merge(merge(a, equal), b);
        return found;
    }
    int countLess(int x) const {  // rank: how many keys are < x
        int res = 0;
        for (Node* t = root; t;) {
            if (t->key < x) {
                res += size(t->left) + 1;
                t = t->right;
            } else {
                t = t->left;
            }
        }
        return res;
    }
    int kth(int k) const {  // 0-indexed, needs k < size()
        Node* t = root;
        while (k != size(t->left)) {
            if (k < size(t->left)) {
                t = t->left;
            } else {
                k -= size(t->left) + 1;
                t = t->right;
            }
        }
        return t->key;
    }

private:
    static int size(Node* t) { return t ? t->size : 0; }
    static void update(Node* t) {
        t->size = 1 + size(t->left) + size(t->right);
    }
    static pair<Node*, Node*> split(Node* t, int key) {
        if (!t) return {nullptr, nullptr};
        if (t->key < key) {  // t and its left side go left; cut the right side
            auto [a, b] = split(t->right, key);
            t->right = a;
            update(t);
            return {t, b};
        }
        auto [a, b] = split(t->left, key);
        t->left = b;
        update(t);
        return {a, t};
    }
    static Node* merge(Node* a, Node* b) {
        if (!a || !b) return a ? a : b;
        if (a->pri > b->pri) {  // higher priority becomes the root
            a->right = merge(a->right, b);
            update(a);
            return a;
        }
        b->left = merge(a, b->left);
        update(b);
        return b;
    }
    static void destroy(Node* t) {
        if (!t) return;
        destroy(t->left);
        destroy(t->right);
        delete t;
    }
};
