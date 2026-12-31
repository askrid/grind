// @leet imports start
#include "../leetcode.h"
// @leet imports end

// @leet start
class Solution {
    bool check(const vector<int>& piles, int h, int k) {
        int acc = 0;
        for (const int v : piles) {
            acc += v/k + (v%k != 0);
            if (acc > h) return false;
        }
        return true;
    }

public:
    int minEatingSpeed(vector<int>& piles, int h) {
        // given k, checking costs O(n)
        // so if we binary search on k, k <= max(piles) = m
        // total time complexity is O(nlogm)
        int hi = *max_element(piles.begin(), piles.end());
        int lo = 1;
        while (lo <= hi) {
            int k = lo + (hi-lo)/2;
            if (check(piles, h, k)) {
                hi = k - 1;
            } else {
                lo = k + 1;
            }
        }
        return lo;
    }
};
// @leet end
