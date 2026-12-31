// Greedy: take the best looking step and never go back.
//
// Use when:  you can argue that swapping any other choice for the greedy one
//            never makes the answer worse (exchange argument).
// Before coding, try to BREAK it: two or three elements, an expensive choice
// that unlocks a cheap one. 3530 looks greedy and is not. If it breaks, the
// next thing to try is DP.
// Cost:      usually O(n), or O(n log n) with a sort or a heap.
#pragma once
#include "../../leetcode.h"

// 55. Can you reach the last index? a[i] = longest jump from i.
bool canJump(const vector<int>& a) {
    int reach = 0;
    for (int i = 0; i < (int)a.size(); i++) {
        if (i > reach) return false;
        reach = max(reach, i + a[i]);
    }
    return true;
}

// 45. Fewest jumps to the last index, which must be reachable. This is BFS
// without a queue: [.., end] is what the current number of jumps can reach.
int minJumps(const vector<int>& a) {
    int jumps = 0, end = 0, reach = 0;
    for (int i = 0; i + 1 < (int)a.size(); i++) {
        reach = max(reach, i + a[i]);
        if (i == end) {  // everything in this level is seen: jump
            jumps++;
            end = reach;
        }
    }
    return jumps;
}

// 134. Where to start a full circle, or -1. If the tank runs dry between
// start and i, no station in between works either: you would arrive there
// with a tank that is not negative, so starting empty is no better.
int gasStation(const vector<int>& gas, const vector<int>& cost) {
    int total = 0, tank = 0, start = 0;
    for (int i = 0; i < (int)gas.size(); i++) {
        total += gas[i] - cost[i];
        tank += gas[i] - cost[i];
        if (tank < 0) {
            start = i + 1;
            tank = 0;
        }
    }
    return total >= 0 ? start : -1;
}

// 135. Fewest candies: at least one each, and more than a neighbor with a
// lower rating. One pass per side; each child needs the larger demand.
int minCandies(const vector<int>& rating) {
    int n = rating.size();
    vector<int> candy(n, 1);
    for (int i = 1; i < n; i++)
        if (rating[i] > rating[i - 1]) candy[i] = candy[i - 1] + 1;
    for (int i = n - 2; i >= 0; i--)
        if (rating[i] > rating[i + 1])
            candy[i] = max(candy[i], candy[i + 1] + 1);
    return accumulate(candy.begin(), candy.end(), 0);
}

// 621. Shortest schedule where equal tasks are at least `gap` slots apart.
// The most frequent task builds (most - 1) frames of gap + 1 slots; the tasks
// that tie with it fill the end. With many kinds of tasks nothing ever idles.
int scheduleLength(const string& tasks, int gap) {
    array<int, 26> cnt{};
    for (char c : tasks) cnt[c - 'A']++;
    int most = ranges::max(cnt), ties = ranges::count(cnt, most);
    return max((int)tasks.size(), (most - 1) * (gap + 1) + ties);
}
