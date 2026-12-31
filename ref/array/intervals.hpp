// Intervals: almost always sort first. What you sort by decides the problem.
//
// Merge overlapping          -> sort by start
// Keep the most disjoint     -> sort by END, greedily take what fits
// How many overlap at once   -> sweep line over start/end events
// Cost:  O(n log n) for the sort.
#pragma once
#include "../../leetcode.h"

// 56. Merge overlapping closed intervals (touching ones merge too).
vector<vector<int>> mergeIntervals(vector<vector<int>> v) {
    ranges::sort(v);
    vector<vector<int>> res;
    for (auto& iv : v) {
        if (!res.empty() && iv[0] <= res.back()[1])
            res.back()[1] = max(res.back()[1], iv[1]);  // may be nested: max
        else
            res.push_back(iv);
    }
    return res;
}

// 435. Most non-overlapping intervals (touching is fine). Taking the earliest
// end is safe: swapping it in for any other first choice leaves more room.
int maxNonOverlapping(vector<vector<int>> v) {
    ranges::sort(v, {}, [](auto& iv) { return iv[1]; });
    int cnt = 0, end = INT_MIN;
    for (auto& iv : v) {
        if (iv[0] < end) continue;
        cnt++;
        end = iv[1];
    }
    return cnt;
}

// 253. Maximum number of half-open intervals [s, e) open at the same time.
// Pairs sort by time, then -1 before +1, so [1, 2) and [2, 3) don't overlap.
int maxOverlap(const vector<vector<int>>& v) {
    vector<pair<int, int>> events;
    for (auto& iv : v) {
        events.push_back({iv[0], +1});
        events.push_back({iv[1], -1});
    }
    ranges::sort(events);
    int open = 0, best = 0;
    for (auto [time, delta] : events) best = max(best, open += delta);
    return best;
}
