// @leet imports start
#include "../leetcode.h"
// @leet imports end

// @leet start
class Solution {
public:
    vector<int> maxSlidingWindow(vector<int>& nums, int k) {
        int n = nums.size();
        vector<int> ans; ans.reserve(n-k+1);

        // while sliding the window if we encounter the element
        // that is greater than or equal to whatever numbers we store,
        // we can remove those numbers because those are never used.
        // so we keep strictly decreasing monotonic array (vector? deque?)
        // push/pop back, and pop front. so we need to use deque.
        // store indices in the deque.
        
        deque<int> dq;
        for (int r = 0; r < n; r++) {
            int l = r - k;
            // at most one pop as r proceeds
            if (!dq.empty() && dq.front() == l)
                dq.pop_front();
            while (!dq.empty() && nums[dq.back()] <= nums[r])
                dq.pop_back();
            dq.push_back(r);
            if (r >= k-1)
                ans.push_back(nums[dq.front()]);
        }
        return ans;
    }
};
// @leet end
