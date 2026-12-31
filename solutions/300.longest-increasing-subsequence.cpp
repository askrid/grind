// @leet imports start
#include "../leetcode.h"
// @leet imports end

// @leet start
class Solution {
public:
    int lengthOfLIS(vector<int>& nums) {
        int n = nums.size();
        vector<int> lis;
        for (int i = 0; i < n; i++) {
            int v = nums[i];
            if (lis.size() == 0 || lis.back() < v)
                lis.push_back(v);
            else {
                // first element >= v.
                auto it = lower_bound(lis.begin(), lis.end(), v);
                *it = v;
            }
        }
        return lis.size();
    }
};
// @leet end
