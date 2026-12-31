// Interval DP: dp[l][r] = answer for the piece between l and r.
//
// Use when:  you split or merge neighbors and the cost depends on the piece,
//            or you compare both ends (palindromes).
// Order:     short pieces first. Either loop over the length, or l downward
//            and r upward, so that everything inside [l, r] is ready.
// Cost:      O(n^2) states; O(n^3) if every state tries every split point.
#pragma once
#include "../../leetcode.h"

// 1547. Cutting a stick costs its current length; best order of cuts?
// Choose which cut comes FIRST in (l, r): the two halves are then independent.
int minCutCost(int n, vector<int> cuts) {
    cuts.push_back(0);
    cuts.push_back(n);
    ranges::sort(cuts);
    int m = cuts.size();
    vector<vector<int>> dp(m, vector<int>(m));
    for (int len = 2; len < m; len++) {
        for (int l = 0; l + len < m; l++) {
            int r = l + len, best = INT_MAX;
            for (int k = l + 1; k < r; k++)
                best = min(best, dp[l][k] + dp[k][r]);
            dp[l][r] = best + cuts[r] - cuts[l];
        }
    }
    return dp[0][m - 1];
}

// 516. Longest palindromic subsequence of s[l..r]: use both ends if they
// match, otherwise drop one of them.
int longestPalindromeSubseq(const string& s) {
    int n = s.size();
    vector<vector<int>> dp(n, vector<int>(n));
    for (int l = n - 1; l >= 0; l--) {
        dp[l][l] = 1;
        for (int r = l + 1; r < n; r++)
            dp[l][r] = s[l] == s[r] ? dp[l + 1][r - 1] + 2
                                    : max(dp[l + 1][r], dp[l][r - 1]);
    }
    return dp[0][n - 1];
}
