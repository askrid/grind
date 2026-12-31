// Longest increasing subsequence (300) in O(n log n).
//
// tails[k] = smallest last value of any increasing subsequence of length k+1.
// A smaller tail is easier to extend, so nothing else is worth remembering.
// tails is always sorted, so binary search finds where x goes.
//
// Strictly increasing: lower_bound. Non-decreasing: upper_bound.
// 2D (354 Russian Dolls): sort by width up, height DOWN for equal widths,
// then LIS on the heights.
#pragma once
#include "../../leetcode.h"

int lengthOfLIS(const vector<int>& a) {
    vector<int> tails;
    for (int x : a) {
        auto it = ranges::lower_bound(tails, x);
        if (it == tails.end()) tails.push_back(x);
        else *it = x;
    }
    return tails.size();
}

// One actual subsequence. tails itself is NOT one: its values come from
// different subsequences. So keep indices, and link each element to the tail
// of length one less at that moment.
vector<int> findLIS(const vector<int>& a) {
    vector<int> tails, prev(a.size(), -1);  // tails holds indices now
    for (int i = 0; i < (int)a.size(); i++) {
        auto it = ranges::lower_bound(tails, a[i], {},
                                      [&](int j) { return a[j]; });
        if (it != tails.begin()) prev[i] = *std::prev(it);
        if (it == tails.end()) tails.push_back(i);
        else *it = i;
    }
    vector<int> res;
    for (int i = tails.empty() ? -1 : tails.back(); i != -1; i = prev[i])
        res.push_back(a[i]);
    ranges::reverse(res);
    return res;
}
