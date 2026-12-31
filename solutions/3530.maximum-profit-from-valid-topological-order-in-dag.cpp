// @leet imports start
#include "../leetcode.h"
// @leet imports end

// @leet start
class Solution {
public:
    int maxProfit(int n, vector<vector<int>>& edges, vector<int>& score) {
        // no.. just running khans algorithm does not cover all cases.
        // let's have min-heap of scores. invariant: only contain valid next node
        // for each pop of u:
        // 1. add idx*score[u] to the profit
        // 2. add to the min-heap score[v] if --indeg[v] becomes 0
        // wait.. is greedily taking the smallest score the global optimal?
        // no, but backtracking visits all possible orders so O(n!) will TLE.
        // we need DP. each state means visited nodes, and the order of these
        // nodes is not important. the current set(=mask) decides the next
        // available nodes in topologcial order.
        // dp solution: O(n*2^n) n=22 -> 22*4*10^6 = 88*10^6
        vector<int> pre(n,0); // prerequisites as mask
        // every indegree is prerequisite
        for (auto const& e : edges) pre[e[1]] |= 1 << e[0];
        vector<int> dp(1<<n,-1); // -1 means not possible in topological order
        dp[0] = 0; // empty set is always possible
        // correctness: next is always bigger than current mask
        // dp[mask] is always final in the loop.
        for (int mask = 0; mask < 1<<n; mask++) {
            if (dp[mask] == -1) continue;
            int cnt = __builtin_popcount(mask) + 1; // next mask bit count
            for (int v = 0; v < n; v++ ) {
                if (mask & 1<<v) continue; // already in mask
                if ((pre[v] & mask) != pre[v]) continue; // prereq not satisfied
                int next = mask | 1<<v;
                dp[next] = max(dp[next], dp[mask]+score[v]*cnt);
            }
        }
        return dp[(1<<n)-1];
    }
};
// @leet end
