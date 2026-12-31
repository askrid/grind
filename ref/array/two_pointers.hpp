// Two pointers: move two indices so that every step rules out a whole group
// of candidates. That is what turns O(n^2) pairs into O(n).
//
// Use when:  the array is sorted, or the answer depends on both ends.
// Cost:      O(n) after sorting.
#pragma once
#include "../../leetcode.h"

// 15. 3Sum: all distinct triplets with sum 0.
// Fix the smallest, then close in on the other two from both sides.
vector<vector<int>> threeSum(vector<int> a) {
    ranges::sort(a);
    int n = a.size();
    vector<vector<int>> res;
    for (int i = 0; i < n && a[i] <= 0; i++) {
        if (i > 0 && a[i] == a[i - 1]) continue;  // same smallest value
        int l = i + 1, r = n - 1;
        while (l < r) {
            int sum = a[i] + a[l] + a[r];
            if (sum < 0) {
                l++;  // a[l] is too small even with the largest partner
            } else if (sum > 0) {
                r--;
            } else {
                res.push_back({a[i], a[l], a[r]});
                l++, r--;
                while (l < r && a[l] == a[l - 1]) l++;  // skip duplicates
            }
        }
    }
    return res;
}

// 42. Trapping Rain Water. Water over i = min(max left, max right) - h[i].
// Move the lower side: the other side is at least as high, so the lower
// side's own max already decides its water.
long long trap(const vector<int>& h) {
    int l = 0, r = (int)h.size() - 1, lmax = 0, rmax = 0;
    long long water = 0;
    while (l < r) {
        if (h[l] < h[r]) {
            lmax = max(lmax, h[l]);
            water += lmax - h[l++];
        } else {
            rmax = max(rmax, h[r]);
            water += rmax - h[r--];
        }
    }
    return water;
}
