// @leet imports start
#include "../leetcode.h"
// @leet imports end

// @leet start
class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        // is this a 0-1 knapsack problem?
        // this is unbouonded knapsack because we can shoose same item
        // multiple items. but the value of the item diminishes to 1 after
        // the first choice.
        // So this is "diminishing unbounded 0-1 knapsack" problem.
        int n = items.size();
        vector<int> dp(budget+1, 0);
        for (int i = 0; i < n; i++) {
            int value = count_if(items.begin(), items.end(),
                [&](const auto& x) { return x[0]%items[i][0]==0; }
            );
            int price = items[i][1];
            // bounded 0-1 pass w/ value=value
            for (int w = budget; w >= price; w--)
                dp[w] = max(dp[w], dp[w-price]+value);
            // unbounded 0-1 pass w/ value=1
            for (int w = price; w <= budget; w++)
                dp[w] = max(dp[w], dp[w-price]+1);
        }
        return dp[budget];
    }
};
// @leet end
