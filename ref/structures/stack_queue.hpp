// Stack with min, and a queue with min made of two of them.
//
// Stack:  store the minimum so far next to every value. popping restores the
//         previous minimum for free.
// Queue:  push onto `in`, pop from `out`. When `out` is empty, pour `in` over;
//         that reverses the order. Each element moves at most once, so every
//         operation is O(1) amortized.
#pragma once
#include "../../leetcode.h"

// 155. Min Stack
struct MinStack {
    vector<pair<int, int>> st;  // {value, min of everything up to here}

    bool empty() const { return st.empty(); }
    int top() const { return st.back().first; }
    int min() const { return st.back().second; }
    void push(int x) {
        st.push_back({x, empty() ? x : std::min(x, min())});
    }
    void pop() { st.pop_back(); }
};

// 232. Queue using stacks, plus min(). An alternative to the monotonic deque
// for sliding windows; it also works for gcd, and/or, or any associative op.
struct MinQueue {
    MinStack in, out;

    bool empty() const { return in.empty() && out.empty(); }
    void push(int x) { in.push(x); }
    int front() {
        pour();
        return out.top();
    }
    void pop() {
        pour();
        out.pop();
    }
    int min() const {
        if (in.empty()) return out.min();
        if (out.empty()) return in.min();
        return std::min(in.min(), out.min());
    }

private:
    void pour() {
        if (!out.empty()) return;
        while (!in.empty()) {
            out.push(in.top());
            in.pop();
        }
    }
};
