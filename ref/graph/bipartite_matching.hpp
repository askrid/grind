// Maximum bipartite matching (Kuhn): workers to jobs, one each.
//
// Idea:  a new worker takes a free job, or asks the current owner of a job to
//        find another one, who may ask the next, and so on (an augmenting
//        path). If even that fails, this worker can't raise the total.
// Cost:  O(V * E), fast in practice. Hopcroft-Karp gets O(E sqrt(V)).
// Greedy fails: worker 0 likes {A, B}, worker 1 likes {A}. If 0 takes A, 1 is
// stuck, unless 0 can be moved to B.
// With costs it becomes the assignment problem: Hungarian algorithm, or
// bitmask DP when n is small.
#pragma once
#include "../../leetcode.h"

// g[u] = jobs that worker u can do. Returns owner[job], -1 if unassigned.
vector<int> maxMatching(const vector<vector<int>>& g, int jobs) {
    vector<int> owner(jobs, -1);
    vector<bool> tried;
    auto assign = [&](auto& self, int u) -> bool {
        for (int job : g[u]) {
            if (tried[job]) continue;  // already failed in this round
            tried[job] = true;
            if (owner[job] == -1 || self(self, owner[job])) {
                owner[job] = u;
                return true;
            }
        }
        return false;
    };
    for (int u = 0; u < (int)g.size(); u++) {
        tried.assign(jobs, false);
        assign(assign, u);
    }
    return owner;
}
