// Monotonic stack and deque: drop elements that can never be an answer again.
//
// Use when:  nearest greater/smaller element     -> stack
//            max/min of every sliding window     -> deque
// Idea:      if a newer element is at least as good as an older one, the older
//            one is useless. What is left is sorted.
// Cost:      O(n): every index is pushed once and popped at most once.
// Tip:       store indices, not values. You usually need the distance too.
#pragma once
#include "../../leetcode.h"

// 496 / 739. Index of the first greater element to the right, n if none.
// The stack holds indices still waiting for their answer, values decreasing.
vector<int> nextGreater(const vector<int>& a) {
    int n = a.size();
    vector<int> res(n, n), st;
    for (int i = 0; i < n; i++) {
        while (!st.empty() && a[st.back()] < a[i]) {
            res[st.back()] = i;
            st.pop_back();
        }
        st.push_back(i);
    }
    return res;
}

// 84. Largest rectangle in a histogram. When bar i pops bar `top`, the
// rectangle of height h[top] is limited by i on the right and by the new
// stack top on the left. The height 0 at i = n flushes the stack.
long long largestRectangle(const vector<int>& h) {
    int n = h.size();
    vector<int> st;
    long long best = 0;
    for (int i = 0; i <= n; i++) {
        int cur = i < n ? h[i] : 0;
        while (!st.empty() && h[st.back()] >= cur) {
            long long height = h[st.back()];
            st.pop_back();
            int left = st.empty() ? -1 : st.back();
            best = max(best, height * (i - left - 1));
        }
        st.push_back(i);
    }
    return best;
}

// 239. Maximum of every window of size k. The deque holds indices inside the
// window with decreasing values, so the front is the maximum.
vector<int> maxSlidingWindow(const vector<int>& a, int k) {
    deque<int> dq;
    vector<int> res;
    for (int i = 0; i < (int)a.size(); i++) {
        if (!dq.empty() && dq.front() == i - k) dq.pop_front();  // left window
        while (!dq.empty() && a[dq.back()] <= a[i]) dq.pop_back();
        dq.push_back(i);
        if (i >= k - 1) res.push_back(a[dq.front()]);
    }
    return res;
}
