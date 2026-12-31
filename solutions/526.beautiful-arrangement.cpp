// @leet imports start
#include "../leetcode.h"
// @leet imports end

// @leet start
class Solution {
public:
    int countArrangement(int n) {
        // n=15, O(n!) will TLE. let's try O(2^n). this will be DP, not backtracking
        // bruteforce: backtrack every n! permutations. in each step, iterate
        // over i that is not included in the current state. if condition is true,
        // add i to the state, and call recursive, and then remove i from the state.
        // if all numbers used, add 1 to the answer counter.
        // dp array of size 2^n is bitset->count. answer is dp[2^n-1].
        // dp[0] = 1, dp[next] += dp[cur] if valid.
        // the time complextiy is actually O(n*2^n).
        vector<int> dp(1<<n,0);
        dp[0] = 1;
        for (int mask = 0; mask < 1<<n; mask++) {
            if (dp[mask] == 0) continue; // nothing to add to next, skip fast
            int i = __builtin_popcount(mask)+1;
            for (int x = 1; x <= n; x++) {
                if (mask & (1 << (x-1))) continue; // x already in the set
                if (x%i && i%x) continue; // not beautiful
                dp[mask | (1 << (x-1))] += dp[mask];
            }
        }
        return dp[(1<<n)-1];
    }
};
// @leet end
