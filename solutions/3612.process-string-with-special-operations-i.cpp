// @leet imports start
#include "../leetcode.h"
// @leet imports end

// @leet start
class Solution {
public:
    string processStr(string s) {
        deque<char> res;
        bool isrev = false;
        for (char c : s) {
            if (c == '*') {
                if (res.empty()) continue;
                if (isrev) res.pop_front();
                else res.pop_back();
            } else if (c == '#') {
                int n = res.size();
                for (int i=0; i<n; i++) res.push_back(res[i]);
            } else if (c == '%') {
                isrev = !isrev;
            } else {
                if (isrev) res.push_front(c);
                else res.push_back(c);
            }
        }
        if (isrev) return string(res.rbegin(), res.rend());
        return string(res.begin(), res.end());
    }
};
// @leet end
