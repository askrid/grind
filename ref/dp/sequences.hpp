// DP on two sequences: dp[i][j] = answer for the first i characters of one and
// the first j of the other. Look at the last character of each.
//
// Cost:   O(n * m) time. One row of space is enough for the value; keep the
//         whole table if you must rebuild the solution.
// Family: LCS, edit distance, distinct subsequences, wildcard and regex.
#pragma once
#include "../../leetcode.h"

// 1143. Longest common subsequence, rebuilt from the table.
string longestCommonSubsequence(const string& a, const string& b) {
    int n = a.size(), m = b.size();
    vector<vector<int>> dp(n + 1, vector<int>(m + 1));
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= m; j++)
            dp[i][j] = a[i - 1] == b[j - 1] ? dp[i - 1][j - 1] + 1
                                            : max(dp[i - 1][j], dp[i][j - 1]);
    string res;  // walk back from the corner
    for (int i = n, j = m; i > 0 && j > 0;) {
        if (a[i - 1] == b[j - 1]) {
            res += a[i - 1];
            i--, j--;
        } else if (dp[i - 1][j] >= dp[i][j - 1]) {
            i--;
        } else {
            j--;
        }
    }
    ranges::reverse(res);
    return res;
}

// 72. Edit distance in one row. While filling row i, dp[j] is still
// dp[i-1][j], dp[j-1] is already dp[i][j-1], and diag keeps dp[i-1][j-1].
int editDistance(const string& a, const string& b) {
    int n = a.size(), m = b.size();
    vector<int> dp(m + 1);
    iota(dp.begin(), dp.end(), 0);
    for (int i = 1; i <= n; i++) {
        int diag = dp[0];
        dp[0] = i;
        for (int j = 1; j <= m; j++) {
            int up = dp[j];
            if (a[i - 1] == b[j - 1]) dp[j] = diag;
            else dp[j] = 1 + min({diag, up, dp[j - 1]});  // replace, del, ins
            diag = up;
        }
    }
    return dp[m];
}
