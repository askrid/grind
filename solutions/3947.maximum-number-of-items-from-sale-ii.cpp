// @leet imports start
#include "../leetcode.h"
// @leet imports end

// @leet start
class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        sort(items.begin(), items.end(), [](const auto& a, const auto& b) {
            return a[1] < b[1];
        });
        int n = items.size();
        int cheapest = items[0][1];
        unordered_map<int,int> fcnt;
        int fmax = items[0][0];
        for (const auto& item : items) {
            fcnt[item[0]]++;
            fmax = max(fmax, item[0]);
        }
        int ans = 0;
        for (int i = 0; i < n; i++) {
            int price = items[i][1], factor = items[i][0];
            if (price >= 2*cheapest || price > budget) break;
            int boost = -1;
            for (int x = factor; x <= fmax; x += factor) {
                boost += fcnt[x];
            }
            while (budget >= price && boost > 0) {
                budget -= price;
                boost--;
                ans += 2;
            }
        }
        ans += budget/cheapest;
        return ans;
    }
};
// @leet end
