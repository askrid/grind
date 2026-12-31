// @leet imports start
#include "../leetcode.h"
// @leet imports end

// @leet start
class Solution {
public:
    vector<vector<int>> findFarmland(vector<vector<int>>& land) {
        int m = land.size(), n = land[0].size();
        vector<vector<int>> groups;

        auto visit = [&](int r0, int c0) {
            land[r0][c0] = -1;
            int r1 = r0+1, c1 = c0+1;
            while (r1 < m && land[r1][c0] == 1)
                land[r1++][c0] = -1;
            while (c1 < n && land[r0][c1] == 1)
                land[r0][c1++] = -1;
            groups.push_back({r0,c0,r1-1,c1-1});
            for (int i = r0+1; i < r1; i++) {
                for (int j = c0+1; j < c1; j++) {
                    land[i][j] = -1;
                }
            }
        };

        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (land[i][j] == 1) visit(i, j);
            }
        }
        return groups;
    }
};
// @leet end
