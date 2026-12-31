// @leet imports start
#include "../leetcode.h"
// @leet imports end

// @leet start
class Solution {
public:
    long long maxProduct(vector<int>& nums) {
        // max. integer of long long
        // = 2^63 = 10 * 10^18 = 10^19
        //
        // There are 4 cases for signs:
        // 1. p,p,p
        // 2. p,p,n
        // 3. p,n,n
        // 4. n,n,n
        //
        // we don't need to always flip negative to postiive.
        // one modification can fix any negative product into positive product.
        // to maximize the product, we need 3 largest absolute numbers.
        // then modify the smallest absolute value into 10^5.
        // in any cases of above 4, we can set the sign to make the product
        // positive.
        //
        // for picking 3 largest elements, we can use
        // 1. sorting - O(nlogn)
        // 2. min heap - O(nlogk) = O(n) when k=3
        // 3. track 3 variables - O(n)
        //
        // actually, we don't even need the third element. We only need to pick
        // 2 largest elements.
        long long a = 0, b = 0;
        for (int num : nums) {
            num = abs(num);
            if (num >= a) {
                b = a; a = num;
            } else if (num >= b) {
                b = num;
            }
        }
        return a * b * 1e5;
    }
};
// @leet end
