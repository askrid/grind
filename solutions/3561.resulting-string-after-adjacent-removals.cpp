// @leet imports start
#include "../leetcode.h"
// @leet imports end

// @leet start
class Solution {
    bool iscons(char x, char y) {
        int d = abs(x-y);
        return d == 1 || d == 25;
    }
public:
    string resultingString(string s) {
        string res;
        for (char cur : s) {
            if (res.empty()) { res.push_back(cur); continue; }
            if (iscons(res.back(), cur)) res.pop_back();
            else res.push_back(cur);
        }
        return res;
    }
};
// @leet end
