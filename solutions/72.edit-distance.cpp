// @leet imports start
#include "../leetcode.h"
// @leet imports end

// @leet start
class Solution {
public:
    int minDistance(string word1, string word2) {
        // 2D dp with sentinal values
        int m = word1.length(), n = word2.length();
        vector<vector<int>> dp(m+1, vector<int>(n+1, 0));
        for (int i = 1; i <= m; i++)
            dp[i][0] = i;
        for (int j = 1; j <= n; j++)
            dp[0][j] = j;
        for (int i = 1; i <= m; i++) {
            for (int j = 1; j <= n; j++) {
                dp[i][j] = min({dp[i-1][j]+1, dp[i][j-1]+1, 
                        dp[i-1][j-1] + (word1[i-1]!=word2[j-1])});
            }
        }
        return dp[m][n];
    }
};
// @leet end
