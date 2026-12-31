// Fenwick tree (binary indexed tree): prefix sums that can be updated.
//
// Use when:  sums (or counts) over ranges, with updates in between. It needs
//            an inverse (sum = prefix - prefix), so for min/max use a segment
//            tree.
// Layout:    1-indexed inside. t[i] = sum of the lowbit(i) elements ending at
//            i, where lowbit(i) = i & -i is the lowest set bit.
//              prefix(i): remove the lowest bit until 0   -> log n blocks
//              add(i):    add the lowest bit until past n -> all blocks over i
// Cost:      O(log n) per operation, n + 1 numbers, very small constant.
#pragma once
#include "../../leetcode.h"

struct Fenwick {
    vector<long long> t;

    explicit Fenwick(int n) : t(n + 1) {}

    int size() const { return t.size() - 1; }
    void add(int i, long long x) {  // a[i] += x
        for (i++; i <= size(); i += i & -i) t[i] += x;
    }
    long long prefix(int n) const {  // sum of the first n elements
        long long s = 0;
        for (; n > 0; n -= n & -n) s += t[n];
        return s;
    }
    long long sum(int l, int r) const { return prefix(r) - prefix(l); }

    // Smallest i with a[0] + ... + a[i] >= k, or size() if none. All values
    // must be >= 0. With counts in the tree this is the k-th smallest
    // (k from 1). Takes the largest block that still stays below k.
    int lowerBound(long long k) const {
        int pos = 0;
        for (int step = bit_floor(t.size()); step > 0; step /= 2) {
            if (pos + step <= size() && t[pos + step] < k) {
                pos += step;
                k -= t[pos];
            }
        }
        return pos;
    }
};

// Range add and range sum. With d = difference array, a[j] = d[0] + ... + d[j],
// so the sum of the first n elements = sum over t < n of d[t] * (n - t).
struct RangeFenwick {
    Fenwick d, dt;  // d[t] and d[t] * t

    explicit RangeFenwick(int n) : d(n), dt(n) {}

    void add(int l, int r, long long x) {  // a[l, r) += x
        addDiff(l, x);
        addDiff(r, -x);
    }
    long long prefix(int n) const { return n * d.prefix(n) - dt.prefix(n); }
    long long sum(int l, int r) const { return prefix(r) - prefix(l); }

private:
    void addDiff(int i, long long x) {  // i == size is a no-op
        d.add(i, x);
        dt.add(i, x * i);
    }
};

// 315. For every element, how many smaller ones are to its right. Scan from
// the right and count what was seen. Values can be huge, only their order
// matters: replace each value by its rank (coordinate compression).
vector<int> countSmaller(const vector<int>& a) {
    vector<int> vals = a;
    ranges::sort(vals);
    vals.erase(unique(vals.begin(), vals.end()), vals.end());
    Fenwick seen(vals.size());
    vector<int> res(a.size());
    for (int i = (int)a.size() - 1; i >= 0; i--) {
        int rank = ranges::lower_bound(vals, a[i]) - vals.begin();
        res[i] = seen.prefix(rank);
        seen.add(rank, 1);
    }
    return res;
}
