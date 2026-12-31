// Digit DP: count numbers up to N with some property of their digits.
//
// Use when:  N is huge (10^9 to 10^18) but the property only needs a little
//            memory: digits used so far, digit sum, last digit, remainder.
// State:     position, that memory, and two flags:
//   tight    the prefix equals N's prefix, so the next digit is limited
//   started  we are past the leading zeros
// Only non-tight states repeat, so only those are cached.
// Range:     count(L..R) = count(R) - count(L - 1).
// Cost:      digits x memory states x 10.
#pragma once
#include "../../leetcode.h"

// 2376. How many numbers in [1, n] have all digits different?
int countSpecialNumbers(int n) {
    string s = to_string(n);
    vector<vector<int>> memo(s.size(), vector<int>(1 << 10, -1));
    // used = set of digits so far. used == 0 means not started, so here the
    // `started` flag comes for free.
    auto count = [&](auto& self, int pos, int used, bool tight) -> int {
        if (pos == (int)s.size()) return used != 0;  // 0 itself doesn't count
        if (!tight && memo[pos][used] != -1) return memo[pos][used];
        int limit = tight ? s[pos] - '0' : 9, res = 0;
        for (int d = 0; d <= limit; d++) {
            if (used >> d & 1) continue;
            bool leadingZero = used == 0 && d == 0;
            int nextUsed = leadingZero ? 0 : used | 1 << d;
            res += self(self, pos + 1, nextUsed, tight && d == limit);
        }
        if (!tight) memo[pos][used] = res;
        return res;
    };
    return count(count, 0, 0, true);
}
