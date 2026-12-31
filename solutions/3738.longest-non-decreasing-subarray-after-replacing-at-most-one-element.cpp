// @leet imports start
#include "../leetcode.h"
// @leet imports end

// @leet start
class Solution {
public:
    int longestSubarray(vector<int>& nums) {
        int n = nums.size();
        int pre = 0;
        int l = 0;
        int ans = 1;
        while (l < n) {
            // get cur window
            int r = l;
            while (r < n-1 && nums[r]<=nums[r+1])
                r++;
            int cur = r-l+1;

            // can use cur window, capped by the whole array
            ans = max(ans, min(n,cur+1));

            // can join prev and cur windows
            if (pre > 0) {
                // increase nums[l] to nums[l-1] => nums[l-1] <= nums[l+1]
                // decrease nums[l-1] to nums[l] => nums[l-2] <= nums[l]
                if (pre==1 || cur==1 || nums[l+1]>=nums[l-1] || nums[l]>=nums[l-2] )
                    ans = max(ans, pre+cur);
            }
            pre = cur;
            l = r+1;
        }
        return ans;
    }
};
// @leet end
