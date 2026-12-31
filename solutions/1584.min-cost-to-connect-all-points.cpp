// @leet imports start
#include "../leetcode.h"
#include <queue>
// @leet imports end

// @leet start
class Solution {
public:
    int minCostConnectPoints(vector<vector<int>>& points) {
        int n = points.size();
        // lets do prim algorithm because the input is similar to adj. list
        // and the graph is dense
        vector<bool> in(n, false);
        priority_queue<pair<int, int>, vector<pair<int,int>>, greater<>> pq;
        pq.emplace(0,0);
        int total = 0;
        while (!pq.empty()) {
            auto [w, u] = pq.top(); pq.pop();
            if (in[u]) continue;
            in[u] = true; total += w;
            for (int v = 0; v < n; v++) {
                if (in[v]) continue;
                int wv = abs(points[u][0]-points[v][0]) + abs(points[u][1]-points[v][1]);
                pq.emplace(wv, v); 
            }
        }
        return total;
    }
};
// @leet end
