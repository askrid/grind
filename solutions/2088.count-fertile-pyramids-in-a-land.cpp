// @leet imports start
#include "../leetcode.h"
// @leet imports end

// @leet start
class Solution {
public:
    int countPyramids(vector<vector<int>>& grid) {
        int m = grid.size(), n = grid[0].size();
        int ans = 0;
        vector<int> h(n, 0);

        auto scan = [&](const vector<int>& row) -> void {
            int lprev = h[0];
            h[0] = row[0];
            for (int j = 1; j < n-1; j++) {
                int old = h[j];
                h[j] = row[j] ? min({lprev,h[j],h[j+1]}) + 1 : 0;
                lprev = old;
                ans += max(h[j]-1, 0);
            }
            h[n-1] = row[n-1];
        };

        for (int i = m-1; i >= 0; i--) scan(grid[i]);
        h.assign(n, 0);
        for (int i = 0; i < m; i++) scan(grid[i]);
        return ans;
    }
};
// @leet end
