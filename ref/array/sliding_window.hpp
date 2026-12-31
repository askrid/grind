// Sliding window: keep a window [l, r], extend r by one, fix it by moving l.
//
// Use when:  the question is about contiguous subarrays, and validity is
//            monotonic: shrinking a valid window keeps it valid (or growing
//            does). Negative numbers break this for sums: use prefix sums.
// Cost:      O(n), because l and r only move right.
//
// Longest valid:   shrink while INVALID, then update the answer.
// Shortest valid:  while VALID, update the answer, then shrink.
// Exactly k:       atMost(k) - atMost(k - 1).
#pragma once
#include "../../leetcode.h"

// 3. Longest substring without repeating characters (longest valid).
int longestUnique(const string& s) {
    array<int, 256> cnt{};
    int best = 0;
    for (int l = 0, r = 0; r < (int)s.size(); r++) {
        cnt[(unsigned char)s[r]]++;
        while (cnt[(unsigned char)s[r]] > 1) cnt[(unsigned char)s[l++]]--;
        best = max(best, r - l + 1);
    }
    return best;
}

// 209. Shortest subarray with sum >= target, positive numbers (shortest
// valid). Returns 0 if there is none.
int minSubarrayLen(int target, const vector<int>& a) {
    int best = INT_MAX;
    long long sum = 0;
    for (int l = 0, r = 0; r < (int)a.size(); r++) {
        sum += a[r];
        while (sum >= target) {
            best = min(best, r - l + 1);
            sum -= a[l++];
        }
    }
    return best == INT_MAX ? 0 : best;
}

// 992. Subarrays with exactly k distinct values. "Exactly" is not monotonic,
// but "at most" is, and every window ending at r with start in [l, r] counts.
long long atMostKDistinct(const vector<int>& a, int k) {
    unordered_map<int, int> cnt;
    long long res = 0;
    for (int l = 0, r = 0; r < (int)a.size(); r++) {
        cnt[a[r]]++;
        while ((int)cnt.size() > k) {
            if (--cnt[a[l]] == 0) cnt.erase(a[l]);
            l++;
        }
        res += r - l + 1;
    }
    return res;
}

long long exactlyKDistinct(const vector<int>& a, int k) {
    return atMostKDistinct(a, k) - atMostKDistinct(a, k - 1);
}
