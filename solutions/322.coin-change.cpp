// @leet imports start
#include "../leetcode.h"
// @leet imports end

// @leet start
class Solution {
public:
    int coinChange(vector<int>& coins, int amount) {
        vector<int> dp(amount+1, -1); // [0, amount]
        dp[0] = 0;
        for (int cur = 1; cur <= amount; cur++) {
            for (int coin : coins) {
                int prev = cur-coin;
                if (prev >= 0 && dp[prev] != -1) {
                    dp[cur] = dp[cur] == -1
                        ? dp[prev] + 1
                        : min(dp[cur], dp[prev] + 1);
                }
            }
        }
        return dp[amount];
    }
};
// @leet end
