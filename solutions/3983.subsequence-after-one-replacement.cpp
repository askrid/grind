// @leet imports start
#include "../leetcode.h"
// @leet imports end

// @leet start
class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int n = s.length(), m = t.length();
        if (n > m) return false;
        int len0 = 0, len1 = 0;
        for (int i = 0; i < m; i++) {
            len1 = max(len0+1, len1+(s[len1]==t[i]));
            len0 += (s[len0]==t[i]);
            if (max(len0,len1) == n) return true;
        }
        return false;
    }
};
// @leet end
