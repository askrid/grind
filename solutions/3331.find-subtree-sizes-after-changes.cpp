// @leet imports start
#include "../leetcode.h"
// @leet imports end

// @leet start
class Solution {
    int n;
    vector<vector<int>> children; // for dfs traversal
    string_view s;
    int sidx[26]; // ancestor tracking

    void dfs(vector<int>& parent, int node) {
        int c = s[node];
        int ancestor = sidx[c-'a'];
        if (ancestor != -1) 
            parent[node] = ancestor;
        sidx[c-'a'] = node;
        for (int ch : children[node]) dfs(parent, ch);
        sidx[c-'a'] = ancestor;
    }

public:
    vector<int> findSubtreeSizes(vector<int>& parent, string s) {
        n = parent.size();
        this->s = s;
        for (int i = 0; i < 26; i++) sidx[i] = -1;
        children.assign(n, {});
        for (int ch = 1; ch < n; ch++)
            children[parent[ch]].push_back(ch);

        // parent updated
        dfs(parent, 0);

        // topological sort for getting sizes
        vector<int> sizes(n, 1);
        vector<int> indeg(n, 0);
        queue<int> q;
        for (int i = 1; i < n; i++) indeg[parent[i]]++;
        for (int i = 0; i < n; i++)
            if (indeg[i] == 0) q.push(i);
        while (!q.empty()) {
            int cur = q.front(); q.pop();
            int par = parent[cur];
            if (par == -1) continue;
            sizes[par] += sizes[cur];
            if (--indeg[par] == 0)
                q.push(par);
        }
        return sizes;
    }
};
// @leet end
