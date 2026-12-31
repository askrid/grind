// @leet imports start
#include "../leetcode.h"
#include <queue>
// @leet imports end

// @leet start
class MedianFinder {
    using MinHeap = priority_queue<int, vector<int>, greater<int>>;
    using MaxHeap = priority_queue<int>;
    MaxHeap lh;
    MinHeap rh;
public:
    MedianFinder() = default;
    
    void addNum(int num) {
        // size(lh) - size(rh) in [0,1]
        if (lh.empty() || num <= lh.top()) {
            lh.push(num);
        } else {
            rh.push(num);
        }
        // rebalance
        if (lh.size() == rh.size() + 2) {
            rh.push(lh.top());
            lh.pop();
        } else if (lh.size() + 1 == rh.size()) {
            lh.push(rh.top());
            rh.pop();
        }
    }
    
    double findMedian() {
        if (lh.size() == rh.size()) {
            return (lh.top()+rh.top())/2.0;
        }
        return lh.top();
    }
};

/**
 * Your MedianFinder object will be instantiated and called as such:
 * MedianFinder* obj = new MedianFinder();
 * obj->addNum(num);
 * double param_2 = obj->findMedian();
 */
// @leet end
