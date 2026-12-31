// Sparse table: range minimum in O(1), when the array never changes.
//
// Layout:  t[j][i] = min of the 2^j elements starting at i.
// Query:   cover [l, r) with two blocks of the largest power of two that fits,
//          one from each end. They overlap, which is harmless for min, max,
//          gcd, and, or. It would be wrong for sums.
// Cost:    O(n log n) build and space, O(1) query, no updates.
#pragma once
#include "../../leetcode.h"

struct SparseTable {
    vector<vector<int>> t;

    explicit SparseTable(const vector<int>& a) : t{a} {
        int n = a.size();
        for (int len = 2; len <= n; len *= 2) {
            const auto& half = t.back();
            vector<int> row(n - len + 1);
            for (int i = 0; i + len <= n; i++)
                row[i] = min(half[i], half[i + len / 2]);
            t.push_back(std::move(row));
        }
    }
    int query(int l, int r) const {  // min of [l, r), needs l < r
        int j = bit_width(unsigned(r - l)) - 1;
        return min(t[j][l], t[j][r - (1 << j)]);
    }
};
