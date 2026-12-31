// Prefix sums and difference arrays: two directions of the same idea.
//
// p[i] = sum of the first i elements, so sum of [l, r) = p[r] - p[l].
//
// Use when:  many range sums, no updates            -> prefix sum
//            count subarrays with a given sum       -> prefix sum + hash map
//            many range adds, read once at the end  -> difference array
//            updates and queries mixed              -> range_query/fenwick.hpp
// Cost:      O(n) build, O(1) per query or per range add.
#pragma once
#include "../../leetcode.h"

// 560. Number of subarrays with sum k (negative numbers allowed).
// [l, r) works iff p[l] = p[r] - k, so count the earlier prefixes.
long long subarraySum(const vector<int>& a, int k) {
    unordered_map<long long, int> seen{{0, 1}};  // the empty prefix
    long long p = 0, res = 0;
    for (int x : a) {
        p += x;
        if (auto it = seen.find(p - k); it != seen.end()) res += it->second;
        seen[p]++;
    }
    return res;
}

// 304. Sum of the rectangle [r1, r2) x [c1, c2) in O(1).
struct PrefixSum2D {
    vector<vector<long long>> p;  // p[i][j] = sum of the first i rows, j cols

    explicit PrefixSum2D(const vector<vector<int>>& a)
        : p(a.size() + 1, vector<long long>(a[0].size() + 1)) {
        for (size_t i = 0; i < a.size(); i++)
            for (size_t j = 0; j < a[0].size(); j++)
                p[i + 1][j + 1] = a[i][j] + p[i][j + 1] + p[i + 1][j] - p[i][j];
    }
    long long sum(int r1, int c1, int r2, int c2) const {
        return p[r2][c2] - p[r1][c2] - p[r2][c1] + p[r1][c1];
    }
};

// 370 / 1109. Apply updates {l, r, x} = "add x to [l, r)", return the array.
// Store only where the value changes; the prefix sum rebuilds the array.
vector<long long> rangeAdds(int n, const vector<array<int, 3>>& updates) {
    vector<long long> d(n + 1);
    for (auto [l, r, x] : updates) {
        d[l] += x;
        d[r] -= x;
    }
    partial_sum(d.begin(), d.end(), d.begin());
    d.pop_back();
    return d;
}
