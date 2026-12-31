// @leet imports start
#include "../leetcode.h"
// @leet imports end

// @leet start
class Solution {
public:
    string kthDistinct(vector<string>& arr, int k) {
        unordered_map<string,int> cnt;
        for (const auto& s : arr)
            cnt[s]++;
        for (const auto& s : arr) {
            if (cnt[s] == 1) k--; // no need to update cnt because we only encounter s once.
            if (k == 0) return s;
        }
        return "";
    }
};
// @leet end
