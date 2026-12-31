// LFU cache (460): evict the least frequently used key, ties by least recent.
// O(1) get and put.
//
// buckets:  use count -> keys with that count, most recent first.
// entries:  key -> value, count, and its position inside the bucket.
// minFreq:  the smallest non-empty bucket. No search needed, because it only
//           changes in two ways: a new key sets it to 1, and using the last
//           key of bucket minFreq moves that key (and so the min) up by one.
#pragma once
#include "../../leetcode.h"

class LFUCache {
    struct Entry {
        int val, freq;
        list<int>::iterator pos;
    };
    int cap, minFreq = 0;
    unordered_map<int, Entry> entries;
    unordered_map<int, list<int>> buckets;

    void touch(int key, Entry& e) {
        auto& from = buckets[e.freq];
        from.erase(e.pos);
        if (from.empty()) {
            buckets.erase(e.freq);
            if (minFreq == e.freq) minFreq++;
        }
        auto& to = buckets[++e.freq];
        to.push_front(key);
        e.pos = to.begin();
    }

public:
    explicit LFUCache(int capacity) : cap(capacity) {}

    int get(int key) {
        auto it = entries.find(key);
        if (it == entries.end()) return -1;
        touch(key, it->second);
        return it->second.val;
    }
    void put(int key, int val) {
        if (cap == 0) return;
        if (auto it = entries.find(key); it != entries.end()) {
            it->second.val = val;
            touch(key, it->second);
            return;
        }
        if ((int)entries.size() == cap) {
            auto& least = buckets[minFreq];
            entries.erase(least.back());
            least.pop_back();
            if (least.empty()) buckets.erase(minFreq);
        }
        auto& ones = buckets[1];
        ones.push_front(key);
        entries[key] = {val, 1, ones.begin()};
        minFreq = 1;
    }
};
