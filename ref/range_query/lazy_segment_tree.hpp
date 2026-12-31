// Lazy segment tree: range update AND range query. Here: add on a range, sum
// and max of a range.
//
// Lazy tag:  lz[v] = an add that already counts in sum[v] and mx[v], but that
//            the children don't know about yet. push() hands it down, and only
//            happens when we have to go below v.
// Cost:      O(log n) per operation: on every level at most two nodes are
//            partly covered, and only those are opened. 4n numbers.
// Follow-up: "assign" instead of add. Then the order of tags matters: a new
//            assign replaces the old tag instead of being added to it.
#pragma once
#include "../../leetcode.h"

struct LazySegmentTree {
    int n;
    vector<long long> sum, mx, lz;

    explicit LazySegmentTree(int n) : n(n), sum(4 * n), mx(4 * n), lz(4 * n) {}

    void add(int l, int r, long long x) { add(1, 0, n, l, r, x); }  // [l, r)
    long long rangeSum(int l, int r) { return rangeSum(1, 0, n, l, r); }
    long long rangeMax(int l, int r) { return rangeMax(1, 0, n, l, r); }

private:
    // Node v covers [lo, hi), its children [lo, mid) and [mid, hi).
    void apply(int v, int lo, int hi, long long x) {
        sum[v] += x * (hi - lo);
        mx[v] += x;
        lz[v] += x;
    }
    void push(int v, int lo, int hi) {
        int mid = (lo + hi) / 2;
        apply(2 * v, lo, mid, lz[v]);
        apply(2 * v + 1, mid, hi, lz[v]);
        lz[v] = 0;
    }
    void add(int v, int lo, int hi, int l, int r, long long x) {
        if (r <= lo || hi <= l) return;
        if (l <= lo && hi <= r) return apply(v, lo, hi, x);
        push(v, lo, hi);
        int mid = (lo + hi) / 2;
        add(2 * v, lo, mid, l, r, x);
        add(2 * v + 1, mid, hi, l, r, x);
        sum[v] = sum[2 * v] + sum[2 * v + 1];
        mx[v] = max(mx[2 * v], mx[2 * v + 1]);
    }
    long long rangeSum(int v, int lo, int hi, int l, int r) {
        if (r <= lo || hi <= l) return 0;
        if (l <= lo && hi <= r) return sum[v];
        push(v, lo, hi);
        int mid = (lo + hi) / 2;
        return rangeSum(2 * v, lo, mid, l, r) +
               rangeSum(2 * v + 1, mid, hi, l, r);
    }
    long long rangeMax(int v, int lo, int hi, int l, int r) {
        if (r <= lo || hi <= l) return LLONG_MIN;
        if (l <= lo && hi <= r) return mx[v];
        push(v, lo, hi);
        int mid = (lo + hi) / 2;
        return max(rangeMax(2 * v, lo, mid, l, r),
                   rangeMax(2 * v + 1, mid, hi, l, r));
    }
};
