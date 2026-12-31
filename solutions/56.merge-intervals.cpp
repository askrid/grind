// @leet imports start
#include "../leetcode.h"
// @leet imports end

// @leet start
class Solution {
public:
    vector<vector<int>> merge(vector<vector<int>>& intervals) {
        sort(intervals.begin(), intervals.end(), [](auto const& a, auto const& b) {
            return a[0] < b[0];
        });
        int w = 0; // last index of merged part
        for (int i = 1; i < intervals.size(); i++) {
            auto const &cur = intervals[i];
            auto &last = intervals[w];
            if (cur[0] <= last[1]) {
                last[1] = max(last[1], cur[1]);
            } else {
                intervals[++w] = std::move(cur);
            }
        }
        intervals.resize(w+1);
        return std::move(intervals);
    }
};
// @leet end
