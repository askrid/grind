// Ring buffer: a growing double-ended queue on one array (641 is the
// fixed-size version).
//
// Layout:    `head` is the slot of the first element; element i lives at
//            (head + i) % capacity, so the contents may wrap around.
// Why size:  with head and tail only, head == tail could mean empty or full.
//            Storing the size avoids that.
// Cost:      O(1) at both ends (amortized when growing), O(1) indexing.
#pragma once
#include "../../leetcode.h"

struct RingBuffer {
    vector<int> buf;
    int head = 0, sz = 0;

    explicit RingBuffer(int cap = 1) : buf(cap) {}

    int size() const { return sz; }
    int operator[](int i) const { return buf[slot(i)]; }
    int front() const { return buf[head]; }
    int back() const { return buf[slot(sz - 1)]; }

    void push_back(int x) {
        if (sz == (int)buf.size()) grow();
        buf[slot(sz++)] = x;
    }
    void push_front(int x) {
        if (sz == (int)buf.size()) grow();
        head = slot(buf.size() - 1);  // one step back, never negative
        buf[head] = x;
        sz++;
    }
    void pop_back() { sz--; }
    void pop_front() {
        head = slot(1);
        sz--;
    }

private:
    int slot(int i) const { return (head + i) % buf.size(); }
    void grow() {  // unwrap into a buffer twice as large
        vector<int> bigger(2 * buf.size());
        for (int i = 0; i < sz; i++) bigger[i] = buf[slot(i)];
        buf = std::move(bigger);
        head = 0;
    }
};
