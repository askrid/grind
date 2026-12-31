// @leet imports start
#include "../leetcode.h"
// @leet imports end

// @leet start
class Solution {
public:
    string shiftingLetters(string s, vector<int>& shifts) {
        // shift by 26 is same as shift by 0
        // so lets mod 26 to avoid int overflow
        int n = shifts.size();
        shifts[n-1] %= 26;
        for (int i = n-2; i >= 0; i--) {
            shifts[i] = (shifts[i]+shifts[i+1])%26;
        }
        for (int i = 0; i < n; i++) {
            s[i] = (s[i]-'a'+shifts[i])%26 + 'a';
        }
        return s;
    }
};
// @leet end
