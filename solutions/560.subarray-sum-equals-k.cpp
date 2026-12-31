// @leet imports start
#include "../leetcode.h"
// @leet imports end

// @leet start
class Solution {
public:
    int subarraySum(vector<int>& nums, int k) {
        int n = nums.size();
        int ans = 0;

        // at most n+1 distinct prefix sum values
        unordered_map<int,int> cnt; cnt.reserve(n+1);

        // prefix sum = 0 always exists at first
        int cursum = 0;
        cnt[0]++; 

        for (int num : nums) {
            cursum += num;
            auto it = cnt.find(cursum-k); // cursum-targetsum=k
            if (it != cnt.end()) ans += it->second;
            cnt[cursum]++;
        }
        return ans;
    }
};
// @leet end
