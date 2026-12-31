// @leet imports start
#include "../leetcode.h"
// @leet imports end

// @leet start
struct DSU {
    vector<int> par;
    DSU(int n): par(vector<int>(n, -1)) {}

    int find(int x) { return par[x] < 0 ? x : par[x] = find(par[x]); }

    bool unite(int x, int y) {
        x = find(x); y = find(y);
        if (x == y) return false;
        if (par[x] > par[y]) swap(x, y);
        par[x] += par[y];
        par[y] = x;
        return true;
    }
};

class Solution {
public:
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.length();
        DSU uf(n);
        for (const auto& pair : pairs)
            uf.unite(pair[0], pair[1]);
        string res(n, ' ');
        unordered_map<int, vector<int>> components; // root->indices
        for (int i = 0; i < n; i++)
            components[uf.find(i)].push_back(i);
        for (const auto& [root, indices] : components) {
            vector<char> chars; chars.reserve(indices.size());
            for (int i : indices) chars.push_back(s[i]);
            sort(chars.begin(), chars.end());
            for (int i = 0; i < indices.size(); i++)
                res[indices[i]] = chars[i];
        }
        return res;
    }
};
// @leet end
