// @leet imports start
#include "../leetcode.h"
// @leet imports end

// @leet start
class Solution {
    int gcd(int a, int b) {
        while (b != 0) {
            tie(a, b) = make_tuple(b, a%b);
        }
        return a;
    }

public:
    int maxLength(vector<int>& nums) {
        // either n=2 or gcd=1 to satifsy the condition.
        // n1 = gcd * a1 * a2 * ...
        // n2 = gcd * b1 * b2 * ...
        // prod = gcd^n * a1 * a2 * ... * b1 * b2 * ...
        // lcm = gcd * a1 * a2 * ... * b1 * b2 * ...
        // lcm * gcd = gcd^2 * a1* a2 * ... * b1 * b2 * ...
        // prod = lcm * gcd <=> gcd^n = gcd^2
        int n = nums.size();
        int ans = 2;
        // we find length of longest subarray that all elements are
        // mutually prime.
        int l = 0, r = -1;
        int prod = 1;
        while (++r < n) {
            // prod is like "hashset" of prime factors
            while (gcd(prod, nums[r]) != 1) {
                prod /= nums[l++];
            }
            ans = max(ans, r-l+1);
            prod *= nums[r];
        }
        return ans;
    }
};
// @leet end
