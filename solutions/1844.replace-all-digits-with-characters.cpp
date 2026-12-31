// @leet imports start
#include "../leetcode.h"
// @leet imports end

// @leet start
class Solution {
public:
    string replaceDigits(string s) {
        int n = s.length();
        for (int i = 1; i < n; i += 2) {
            s[i] = s[i] - '0' + s[i-1];
        }
        return s;
    }
};
// @leet end
