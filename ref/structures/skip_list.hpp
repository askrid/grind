// Skip list (1206): an ordered multiset without tree rotations.
//
// Idea:   a sorted linked list with express lanes. Every node is on level 0
//         and is promoted to each next level with probability 1/2.
// Search: start on the top level, go right while the next key is smaller,
//         otherwise drop one level.
// Cost:   O(log n) expected per operation, O(n) space (2 pointers per node on
//         average).
#pragma once
#include "../../leetcode.h"

struct SkipList {
    static constexpr int LEVELS = 20;  // enough for about 2^20 keys
    struct Node {
        int key;
        vector<Node*> next;  // next[i] = successor on level i
    };
    Node head{0, vector<Node*>(LEVELS)};  // sentinel, its key is never read
    mt19937 rng{1};

    SkipList() = default;
    SkipList(const SkipList&) = delete;
    ~SkipList() {
        for (Node* t = head.next[0]; t;) delete exchange(t, t->next[0]);
    }

    bool contains(int key) {
        Node* t = predecessors(key)[0]->next[0];
        return t && t->key == key;
    }
    void insert(int key) {
        auto prev = predecessors(key);
        int height = 1;
        while (height < LEVELS && rng() % 2) height++;
        Node* t = new Node{key, vector<Node*>(height)};
        for (int i = 0; i < height; i++) {
            t->next[i] = prev[i]->next[i];
            prev[i]->next[i] = t;
        }
    }
    bool erase(int key) {  // removes one copy
        auto prev = predecessors(key);
        Node* t = prev[0]->next[0];
        if (!t || t->key != key) return false;
        for (size_t i = 0; i < t->next.size(); i++)
            prev[i]->next[i] = t->next[i];
        delete t;
        return true;
    }

private:
    // On every level, the last node with a smaller key.
    array<Node*, LEVELS> predecessors(int key) {
        array<Node*, LEVELS> prev;
        Node* t = &head;
        for (int i = LEVELS - 1; i >= 0; i--) {
            while (t->next[i] && t->next[i]->key < key) t = t->next[i];
            prev[i] = t;
        }
        return prev;
    }
};
