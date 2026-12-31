// DP on a grid: dp[i][j] depends on a few neighbors that are already final.
//
// Use when:  you may only move right and down, or you look for the largest
//            shape that ends at a cell.
// Order:     visit cells so that every neighbor you read is done. If moves go
//            in all four directions there is no such order: use BFS or
//            Dijkstra, or DFS with memo if values must increase (329).
// Trap:      a blocked cell still has to WRITE its value (0 or infinity).
//            Skipping it with `continue` leaves the previous row's in a 1D dp.
// Cost:      O(n * m) time, one row of space.
#pragma once
#include "../../leetcode.h"

// 64. Cheapest path from the top left to the bottom right.
int minPathSum(const vector<vector<int>>& a) {
    int m = a[0].size();
    vector<int> dp(m, INT_MAX);  // before column j: above; after: this row
    dp[0] = 0;
    for (auto& row : a) {
        dp[0] += row[0];
        for (int j = 1; j < m; j++) dp[j] = min(dp[j], dp[j - 1]) + row[j];
    }
    return dp[m - 1];
}

// 221. Area of the largest square of ones. dp[i][j] = side of the largest one
// whose bottom right corner is (i, j). It needs three squares of side - 1:
// above, left and diagonal, so the smallest of them decides.
int maximalSquare(const vector<vector<int>>& a) {
    int n = a.size(), m = a[0].size(), side = 0;
    vector<vector<int>> dp(n + 1, vector<int>(m + 1));
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= m; j++) {
            if (a[i - 1][j - 1] == 0) continue;  // 2D dp: it is 0 already
            dp[i][j] = 1 + min({dp[i - 1][j], dp[i][j - 1], dp[i - 1][j - 1]});
            side = max(side, dp[i][j]);
        }
    return side * side;
}

// 174. Least health to start with, so that it never drops below 1. Go
// BACKWARDS: from the start you would need both the sum and the lowest point
// so far; from the end, "health needed on entry" is enough.
int minimumHealth(const vector<vector<int>>& a) {
    int n = a.size(), m = a[0].size();
    vector<int> need(m + 1, INT_MAX);
    need[m - 1] = 1;  // just after the last cell
    for (int i = n - 1; i >= 0; i--)
        for (int j = m - 1; j >= 0; j--)
            need[j] = max(1, min(need[j], need[j + 1]) - a[i][j]);
    return need[0];
}
