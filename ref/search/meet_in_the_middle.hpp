// Meet in the middle: split the input, enumerate both halves, combine.
//
// Use when:  subsets of n ~ 40 items: 2^40 is too many, 2 * 2^20 is fine,
//            and the values are too large for a knapsack DP over sums.
// Cost:      O(2^(n/2) * n) time, O(2^(n/2)) space.
#pragma once
#include "../../leetcode.h"

// All 2^k subset sums of a[l, r).
vector<long long> subsetSums(const vector<int>& a, int l, int r) {
    vector<long long> sums{0};
    for (int i = l; i < r; i++) {
        int size = sums.size();
        for (int j = 0; j < size; j++) sums.push_back(sums[j] + a[i]);
    }
    return sums;
}

// 1755. Minimum |subset sum - goal|. For each left sum, the best right sum is
// one of the two neighbors of (goal - left) in sorted order.
long long closestSubsetSum(const vector<int>& a, long long goal) {
    int n = a.size();
    auto left = subsetSums(a, 0, n / 2), right = subsetSums(a, n / 2, n);
    ranges::sort(right);
    long long best = LLONG_MAX;
    for (long long s : left) {
        auto it = ranges::lower_bound(right, goal - s);
        if (it != right.end()) best = min(best, abs(s + *it - goal));
        if (it != right.begin()) best = min(best, abs(s + *prev(it) - goal));
    }
    return best;
}
