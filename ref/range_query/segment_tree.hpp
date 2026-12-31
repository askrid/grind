// Segment tree (iterative): point update, range query for any associative
// operation: min, max, sum, gcd, ...
//
// Layout:  leaves are t[n .. 2n), the parent of i is i / 2.
// Query:   move l and r up together. If l is a right child, its parent covers
//          too much, so take t[l] alone and step right. Same for r, mirrored.
// Cost:    O(n) build, O(log n) update and query, 2n numbers.
// For a different operation, change ID and combine. Order is preserved, so
// combine doesn't have to be commutative.
#pragma once
#include "../../leetcode.h"

struct SegmentTree {
    static constexpr int ID = INT_MAX;  // combine(x, ID) == x
    static int combine(int a, int b) { return min(a, b); }

    int n;
    vector<int> t;

    explicit SegmentTree(const vector<int>& a) : n(a.size()), t(2 * n) {
        ranges::copy(a, t.begin() + n);
        for (int i = n - 1; i > 0; i--) t[i] = combine(t[2 * i], t[2 * i + 1]);
    }
    void set(int i, int x) {
        t[i += n] = x;
        while (i /= 2) t[i] = combine(t[2 * i], t[2 * i + 1]);
    }
    int query(int l, int r) const {  // [l, r); ID if empty
        int left = ID, right = ID;
        for (l += n, r += n; l < r; l /= 2, r /= 2) {
            if (l & 1) left = combine(left, t[l++]);
            if (r & 1) right = combine(t[--r], right);
        }
        return combine(left, right);
    }
};
