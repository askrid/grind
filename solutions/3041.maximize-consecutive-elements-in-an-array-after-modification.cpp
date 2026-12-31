// @leet imports start
#include "../leetcode.h"
// @leet imports end

// @leet start
class Solution {
public:
    int maxSelectedElements(vector<int>& nums) {
        int n = nums.size();
        int ans = 1;
        pair<int,int> cur = {1, 1};

        sort(nums.begin(), nums.end()); // O(nlogn)
        for (int i = 1; i < n; i++) { // O(n)
            int v = nums[i], pv = nums[i-1];
            if (pv == v) {
                cur = {cur.first, max(cur.second, cur.first+1)};
            } else if (pv+1 == v) {
                cur = {cur.first+1, cur.second+1};
            } else if (pv+2 == v) {
                cur = {cur.second+1, 1};
            } else {
                cur = {1, 1};
            }
            ans = max({ans, cur.first, cur.second});
        }
        return ans;
    }
};
// @leet end
