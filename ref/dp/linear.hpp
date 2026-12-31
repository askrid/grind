// Linear DP: the state is a position in the array, sometimes plus a small mode.
//
// How to set up any DP:
//   1. State:      what do I need to know halfway through to finish?
//   2. Transition: what was the last decision?
//   3. Order:      every state after the ones it reads.
//   4. Cost:       number of states x choices per state.
// If a state only reads the previous one, keep variables instead of an array.
#pragma once
#include "../../leetcode.h"

// 53. Kadane. cur = best sum ending HERE: extend the old one or start over.
int maxSubArray(const vector<int>& a) {
    int cur = a[0], best = a[0];
    for (int i = 1; i < (int)a.size(); i++) {
        cur = max(cur + a[i], a[i]);
        best = max(best, cur);
    }
    return best;
}

// 198. House Robber: no two neighbors.
int rob(const vector<int>& a) {
    int prev = 0, cur = 0;  // best without / with the last house allowed
    for (int x : a) tie(prev, cur) = pair(cur, max(cur, prev + x));
    return cur;
}

// 139. Word Break. ok[i] = the first i characters can be split into words.
bool wordBreak(const string& s, const vector<string>& words) {
    int n = s.size();
    vector<bool> ok(n + 1);
    ok[0] = true;
    for (int i = 1; i <= n; i++) {
        for (auto& w : words) {
            int len = w.size();
            if (len <= i && ok[i - len] && s.compare(i - len, len, w) == 0)
                ok[i] = true;
        }
    }
    return ok[n];
}

// 309. Stock with cooldown, as a state machine. After each day we are either
// holding, just sold (tomorrow is a cooldown), or free to buy.
int maxProfitCooldown(const vector<int>& prices) {
    int hold = INT_MIN / 2, sold = INT_MIN / 2, idle = 0;
    for (int p : prices) {
        int prevSold = sold;
        sold = hold + p;
        hold = max(hold, idle - p);
        idle = max(idle, prevSold);
    }
    return max(sold, idle);
}
