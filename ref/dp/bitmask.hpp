// Bitmask DP: the state is a SET of items, stored as the bits of an int.
//
// Use when:  n <= ~20 and you must order, assign or group all items. The key
//            question: is it enough to know WHICH items are done, not in what
//            order? Then n! orders collapse into 2^n sets.
// Order:     adding an item only makes the number larger, so counting masks
//            upward handles every subset before its supersets.
// Cost:      O(2^n * n). O(2^n * n^2) if the last item is part of the state.
//            O(3^n) if every mask loops over its submasks.
#pragma once
#include "../../leetcode.h"

// 526. Count orders of 1..n where the number x at position i divides i or is
// divisible by it. dp[mask] = ways to fill the first popcount(mask) positions
// with exactly the numbers in mask.
int countArrangement(int n) {
    vector<int> dp(1 << n);
    dp[0] = 1;
    for (int mask = 0; mask < 1 << n; mask++) {
        int pos = popcount((unsigned)mask) + 1;
        for (int x = 1; x <= n; x++) {
            int bit = 1 << (x - 1);
            if (mask & bit) continue;
            if (x % pos == 0 || pos % x == 0) dp[mask | bit] += dp[mask];
        }
    }
    return dp.back();
}

// 3530. Order the nodes of a DAG to maximize the sum of score * position.
// dp[mask] = best sum when exactly these nodes are placed, -1 = not reachable.
int maxProfit(int n, const vector<pair<int, int>>& edges,
              const vector<int>& score) {
    vector<int> pre(n);  // pre[v] = set of nodes that must come before v
    for (auto [u, v] : edges) pre[v] |= 1 << u;
    vector<int> dp(1 << n, -1);
    dp[0] = 0;
    for (int mask = 0; mask < 1 << n; mask++) {
        if (dp[mask] == -1) continue;
        int pos = popcount((unsigned)mask) + 1;
        for (int v = 0; v < n; v++) {
            if (mask >> v & 1) continue;
            if ((mask & pre[v]) != pre[v]) continue;  // something is missing
            int& next = dp[mask | 1 << v];
            next = max(next, dp[mask] + score[v] * pos);
        }
    }
    return dp.back();
}

// Shortest route that visits every city once (traveling salesman without the
// way back). The next step costs dist[last][next], so the set alone is not
// enough: dp[mask][last].
int shortestRoute(const vector<vector<int>>& dist) {
    const int INF = INT_MAX / 2;
    int n = dist.size();
    vector<vector<int>> dp(1 << n, vector<int>(n, INF));
    for (int i = 0; i < n; i++) dp[1 << i][i] = 0;  // start anywhere
    for (int mask = 1; mask < 1 << n; mask++) {
        for (int last = 0; last < n; last++) {
            if (dp[mask][last] == INF) continue;
            for (int v = 0; v < n; v++) {
                if (mask >> v & 1) continue;
                int& next = dp[mask | 1 << v][v];
                next = min(next, dp[mask][last] + dist[last][v]);
            }
        }
    }
    return ranges::min(dp.back());
}

// 1986. Fewest work sessions of length `limit` for all tasks. The last session
// is some subset `sub` of the tasks in mask. The loop lists all submasks;
// summed over all masks that is 3^n, since each item is outside the mask, in
// the mask only, or in both.
int minSessions(const vector<int>& tasks, int limit) {
    int n = tasks.size();
    vector<int> sum(1 << n), dp(1 << n, n);
    dp[0] = 0;
    for (int mask = 1; mask < 1 << n; mask++) {
        int low = countr_zero((unsigned)mask);
        sum[mask] = sum[mask & (mask - 1)] + tasks[low];
        for (int sub = mask; sub > 0; sub = (sub - 1) & mask)
            if (sum[sub] <= limit) dp[mask] = min(dp[mask], dp[mask ^ sub] + 1);
    }
    return dp.back();
}
