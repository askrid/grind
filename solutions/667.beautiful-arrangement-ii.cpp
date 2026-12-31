// @leet imports start
#include "../leetcode.h"
// @leet imports end

// @leet start
class Solution {
public:
    vector<int> constructArray(int n, int k) {
        // give one answer and n is huge. also pruning won't work well because
        // it only happens when number of discrete diffs exceeds k.
        // can we build a answer?
        // k = 1: [1,2,..n] gives d={1}
        // k = 2: [1,n,n-1,n-2,...2] gives d={1,n-1}. here n > 3 so 1 != n-1.
        // k = 3: [1,n,2,3,4,...n-1] gives d={1,n-2,n-1}
        vector<int> ans; ans.reserve(n);
        for (int i = 0; i < k; i++)
            ans.push_back(i%2 ? n-(i/2) : 1+(i/2));
        if (k%2) {
            for (int i = 0; i < n-k; i++)
                ans.push_back(2+(k/2)+i);
        } else {
            for (int i = 0; i < n-k; i++)
                ans.push_back(n-((k-1)/2)-1-i);
        }
        return ans;
    }
};
// @leet end
