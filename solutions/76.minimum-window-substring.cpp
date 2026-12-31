// @leet imports start
#include "../leetcode.h"
// @leet imports end

// @leet start
class Solution {
public:
    string minWindow(string s, string t) {
        int m = s.length(), n = t.length();
        int need[128]{};
        for (char c : t) need[c]++;

        int matched = 0;
        int l = 0, r = -1;
        int cnt[128]{};
        int ans_l = 0, ans_n = m;
        while (++r < m) {
            if (++cnt[s[r]] <= need[s[r]]) matched++;
            while (cnt[s[l]] > need[s[l]])
                cnt[s[l++]]--;
            if (matched == n && r-l+1 < ans_n) {
                ans_l = l; ans_n = r-l+1;
            }
        }

        return matched == n
            ? s.substr(ans_l, ans_n)
            : "";
    }
};
// @leet end
