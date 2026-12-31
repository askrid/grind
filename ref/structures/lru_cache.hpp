// LRU cache (146): hash map + doubly linked list, O(1) get and put.
//
// List:      ordered by last use, most recent right after `head`.
// Map:       key -> node, so any node can be moved in O(1).
// Sentinels: head and tail are dummy nodes. Every real node has two
//            neighbors, so unlink and pushFront need no special cases.
// The node stores its key: evicting must also erase it from the map.
// With the standard library: list<pair<int,int>> + list::splice.
#pragma once
#include "../../leetcode.h"

class LRUCache {
    struct Node {
        int key = 0, val = 0;
        Node *prev = nullptr, *next = nullptr;
    };
    int cap;
    unordered_map<int, Node*> nodes;
    Node head, tail;

    void unlink(Node* t) {
        t->prev->next = t->next;
        t->next->prev = t->prev;
    }
    void pushFront(Node* t) {
        t->prev = &head;
        t->next = head.next;
        head.next->prev = t;
        head.next = t;
    }

public:
    explicit LRUCache(int capacity) : cap(capacity) {  // capacity >= 1
        head.next = &tail;
        tail.prev = &head;
    }
    LRUCache(const LRUCache&) = delete;
    ~LRUCache() {
        for (auto& [key, t] : nodes) delete t;
    }

    int get(int key) {
        auto it = nodes.find(key);
        if (it == nodes.end()) return -1;
        unlink(it->second);
        pushFront(it->second);
        return it->second->val;
    }
    void put(int key, int val) {
        if (nodes.contains(key)) {
            get(key);  // moves it to the front
            nodes[key]->val = val;
            return;
        }
        if ((int)nodes.size() == cap) {
            Node* oldest = tail.prev;
            unlink(oldest);
            nodes.erase(oldest->key);
            delete oldest;
        }
        Node* t = new Node{key, val};
        pushFront(t);
        nodes[key] = t;
    }
};
