// DP over a sliding window of states: dp[i] = a[i] + best of dp[i-k .. i-1].
//
// Use when:  the transition takes the max or min over the last k states. The
//            naive loop is O(n * k); a monotonic deque makes it O(n), exactly
//            like array/monotonic.hpp, but over dp instead of the input.
// If the cost depends on both i and j, as in dp[j] + m[j] * x[i], a deque is
// not enough: that is the convex hull trick.
#pragma once
#include "../../leetcode.h"

// 1696. Jump Game VI: from index 0 to the last, jumping at most k, maximize
// the sum of the visited values.
int maxResult(const vector<int>& a, int k) {
    int n = a.size();
    vector<int> dp(n);
    deque<int> dq;  // indices, dp decreasing: the front is the best
    for (int i = 0; i < n; i++) {
        if (!dq.empty() && dq.front() < i - k) dq.pop_front();
        dp[i] = a[i] + (dq.empty() ? 0 : dp[dq.front()]);
        while (!dq.empty() && dp[dq.back()] <= dp[i]) dq.pop_back();
        dq.push_back(i);
    }
    return dp[n - 1];
}

// 1425. Best sum of a non-empty subsequence whose neighbors are at most k
// apart. Same, but you may start anywhere: ignore a negative past.
int constrainedSubsetSum(const vector<int>& a, int k) {
    int n = a.size();
    vector<int> dp(n);
    deque<int> dq;
    for (int i = 0; i < n; i++) {
        if (!dq.empty() && dq.front() < i - k) dq.pop_front();
        dp[i] = a[i] + (dq.empty() ? 0 : max(0, dp[dq.front()]));
        while (!dq.empty() && dp[dq.back()] <= dp[i]) dq.pop_back();
        dq.push_back(i);
    }
    return ranges::max(dp);
}
