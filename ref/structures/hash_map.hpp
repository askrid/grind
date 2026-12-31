// Hash map (706), two ways: chaining and open addressing.
//
// Chaining:         every bucket is a list. Simple, and erase is trivial.
// Open addressing:  everything in flat arrays; on a collision try the next
//                   slot. Faster in practice: no pointers, neighbors share a
//                   cache line. Erase needs care, see below.
// Cost:             O(1) expected while the load factor (items / slots) stays
//                   bounded; O(n) worst case. Rehashing doubles the table, so
//                   it is O(1) amortized, as in a dynamic array.
// Hash function:    with a power-of-two table we use only the low bits, so mix
//                   the key first. Otherwise 0, 1024, 2048, ... all collide.
#pragma once
#include "../../leetcode.h"

// Multiply spreads low bits upward, the shifts bring high bits back down.
inline unsigned mixHash(unsigned x) {
    x = (x ^ (x >> 16)) * 0x45d9f3bu;
    x = (x ^ (x >> 16)) * 0x45d9f3bu;
    return x ^ (x >> 16);
}

struct ChainedHashMap {
    vector<list<pair<int, int>>> buckets{8};
    int sz = 0;

    int size() const { return sz; }

    int* find(int key) {  // nullptr if absent
        for (auto& [k, v] : bucket(key))
            if (k == key) return &v;
        return nullptr;
    }
    void put(int key, int val) {
        if (int* v = find(key)) {
            *v = val;
            return;
        }
        if (sz == (int)buckets.size()) rehash();  // load factor 1
        bucket(key).push_back({key, val});
        sz++;
    }
    bool erase(int key) {
        int removed =
            bucket(key).remove_if([&](auto& kv) { return kv.first == key; });
        sz -= removed;
        return removed;
    }

private:
    list<pair<int, int>>& bucket(int key) {
        return buckets[mixHash(key) & (buckets.size() - 1)];
    }
    void rehash() {
        auto old = std::move(buckets);
        buckets.assign(2 * old.size(), {});
        for (auto& b : old)
            for (auto& kv : b) bucket(kv.first).push_back(kv);
    }
};

// Linear probing with tombstones.
// A lookup walks from the key's home slot until it finds the key or an EMPTY
// slot. So erase must not write EMPTY: that would cut the walk short for keys
// stored further on. It writes DEAD: lookups walk over it, inserts reuse it.
struct OpenHashMap {
    enum State : char { EMPTY, FULL, DEAD };
    struct Slot {
        int key = 0, val = 0;
        State state = EMPTY;
    };
    vector<Slot> slots{8};
    int sz = 0, used = 0;  // used = FULL + DEAD, what makes walks long

    int size() const { return sz; }

    int* find(int key) {
        Slot& s = locate(key);
        return s.state == FULL ? &s.val : nullptr;
    }
    void put(int key, int val) {
        if (2 * (used + 1) > (int)slots.size()) rehash();  // load factor 1/2
        Slot& s = locate(key);
        if (s.state == EMPTY) used++;
        if (s.state != FULL) sz++;
        s = {key, val, FULL};
    }
    bool erase(int key) {
        Slot& s = locate(key);
        if (s.state != FULL) return false;
        s.state = DEAD;
        sz--;
        return true;
    }

private:
    // The slot holding key, or else the slot where it should be inserted.
    // Ends because at least half of the slots are EMPTY.
    Slot& locate(int key) {
        int mask = slots.size() - 1, i = mixHash(key) & mask;
        Slot* dead = nullptr;
        for (; slots[i].state != EMPTY; i = (i + 1) & mask) {
            if (slots[i].state == FULL && slots[i].key == key) return slots[i];
            if (slots[i].state == DEAD && !dead) dead = &slots[i];
        }
        return dead ? *dead : slots[i];
    }
    void rehash() {  // drops tombstones; grows only if live keys need it
        auto old = std::move(slots);
        slots.assign(4 * sz >= (int)old.size() ? 2 * old.size() : old.size(),
                     {});
        sz = used = 0;
        for (auto& s : old)
            if (s.state == FULL) put(s.key, s.val);
    }
};
