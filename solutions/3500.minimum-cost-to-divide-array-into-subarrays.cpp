// @leet imports start
#include "../leetcode.h"
// @leet imports end

// @leet start
class Solution {
public:
    long long minimumCost(vector<int>& nums, vector<int>& cost, int k) {
        // for each index i, we can decide to either include nums[i] into
        // the previous subarray, or start a new subarray from i.
        // how do we construct dp array?
        // the total problem space is O(2^n)
        // using prefix sum, we can get range sum in O(1) every query.
        // we can compute the cost of range [i,j] given the subarr index in
        // O(1) time. and N <= 1000.
        // when splitting at index i, we don't need the absolute subarray index.
        // we only need the index of the last split in order to compute the
        // delta caused by the new split. when splitting [a,d] into [a,b] and [c,d],
        // delta = -nums[c..d]*cost[a..b] + k*cost[c..n-1]
        int n = nums.size();
 
        // since range sum of nums has simple access pattern:
        // nums[0..n-1], nums[1..n-1], ... , nums[n-1..n-1]
        // we optimize out the prefix sum of nums.
        long long snums = 0;
        vector<long long> pcost(n+1,0); // cost[i..j] = pcost[j+1]-pcost[i]
        for (int i = 0; i < n; i++) {
            snums += nums[i];
            pcost[i+1] = pcost[i]+cost[i];
        }

        // d: min cost when the last split is at i.
        vector<long long> d(n,LLONG_MAX);
        d[0] = (snums+k)*pcost[n];   // bootstrap the initial value
        for (int i = 1; i < n; i++) {
            snums -= nums[i-1];
            for (int l = 0; l < i; l++) {
                long long delta = -snums*(pcost[i]-pcost[l]) + k*(pcost[n]-pcost[i]);
                d[i] = min(d[i], d[l]+delta);
            }
        }
        return *min_element(d.begin(), d.end());
    }
};
// @leet end
