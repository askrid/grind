// @leet imports start
#include "../leetcode.h"
// @leet imports end

// @leet start
class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        int n = nums.size();
        if (n <= 3) return n;
        vector<long long> a(nums.begin(), nums.end());           // differences can overflow int
        int ans = 3;
        // states for index i-1 and i-2
        long long kd2 = 0, kd1 = a[1] - a[0], u2d1 = 0;
        int keep2 = 1, keep1 = 2, u1p = 2, u2p = 0;
        for (int i = 2; i < n; i++) {
            long long e = a[i] - a[i-1], gap = a[i] - a[i-2];
            int keep = e == kd1 ? keep1 + 1 : 2;           // run ending at i, no change
            int u2 = 0; long long u2d = 0;                 // a[i-1] was changed (to the midpoint)
            if (gap % 2 == 0) {
                u2d = gap / 2;
                u2 = (keep2 >= 2 && gap == 2 * kd2) ? keep2 + 2 : 3;   // run up to i-2 + mid + a[i], or just 3
            }
            int u1 = keep;                                 // a[i-1] kept, a change happened earlier
            if (e == kd1) u1 = max(u1, u1p + 1);
            if (u2p && e == u2d1) u1 = max(u1, u2p + 1);
            ans = max({ans, min(n, keep + 1), u1, u2});    // keep+1: change a neighbour of the run
            keep2 = keep1; kd2 = kd1; keep1 = keep; kd1 = e; u1p = u1; u2p = u2; u2d1 = u2d;
        }
        return ans;
    }
};
// @leet end
