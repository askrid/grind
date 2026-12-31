// Backtracking: DFS over partial solutions. Choose, recurse, undo.
//
// Use when:  you must LIST all solutions, n is small (about 10-20), or
//            pruning kills most branches. To COUNT or OPTIMIZE when many paths
//            reach the same state, use DP instead (dp/bitmask.hpp).
// Cost:      size of the search tree: subsets 2^n, permutations n!.
//            O(depth) extra space.
// Duplicates: sort, then at one depth never start with the same value twice.
#pragma once
#include "../../leetcode.h"

// 90. All distinct subsets. Every node of the tree is an answer.
vector<vector<int>> subsets(vector<int> a) {
    ranges::sort(a);
    vector<vector<int>> res;
    vector<int> cur;
    auto dfs = [&](auto& self, int start) -> void {
        res.push_back(cur);
        for (int i = start; i < (int)a.size(); i++) {
            if (i > start && a[i] == a[i - 1]) continue;
            cur.push_back(a[i]);
            self(self, i + 1);
            cur.pop_back();
        }
    };
    dfs(dfs, 0);
    return res;
}

// 47. All distinct permutations. Order matters, so scan from 0 every time
// and remember what is used.
vector<vector<int>> permutations(vector<int> a) {
    ranges::sort(a);
    int n = a.size();
    vector<vector<int>> res;
    vector<int> cur;
    vector<bool> used(n);
    auto dfs = [&](auto& self) -> void {
        if ((int)cur.size() == n) {
            res.push_back(cur);
            return;
        }
        for (int i = 0; i < n; i++) {
            if (used[i]) continue;
            // equal values may only be used from left to right
            if (i > 0 && a[i] == a[i - 1] && !used[i - 1]) continue;
            used[i] = true;
            cur.push_back(a[i]);
            self(self);
            cur.pop_back();
            used[i] = false;
        }
    };
    dfs(dfs);
    return res;
}

// 39. Combinations with sum target; each number may be reused (positive,
// distinct). Reuse: recurse with i, not i + 1. Sorted, so we can stop early.
vector<vector<int>> combinationSum(vector<int> a, int target) {
    ranges::sort(a);
    vector<vector<int>> res;
    vector<int> cur;
    auto dfs = [&](auto& self, int start, int left) -> void {
        if (left == 0) {
            res.push_back(cur);
            return;
        }
        for (int i = start; i < (int)a.size() && a[i] <= left; i++) {
            cur.push_back(a[i]);
            self(self, i, left - a[i]);
            cur.pop_back();
        }
    };
    dfs(dfs, 0, target);
    return res;
}

// 51. N-Queens: one queen per row. r + c is constant on one diagonal and
// r - c on the other, so each conflict check is O(1).
vector<vector<string>> nQueens(int n) {
    vector<vector<string>> res;
    vector<string> board(n, string(n, '.'));
    vector<bool> col(n), diag(2 * n), anti(2 * n);
    auto dfs = [&](auto& self, int r) -> void {
        if (r == n) {
            res.push_back(board);
            return;
        }
        for (int c = 0; c < n; c++) {
            int d = r + c, e = r - c + n;
            if (col[c] || diag[d] || anti[e]) continue;
            col[c] = diag[d] = anti[e] = true;
            board[r][c] = 'Q';
            self(self, r + 1);
            board[r][c] = '.';
            col[c] = diag[d] = anti[e] = false;
        }
    };
    dfs(dfs, 0);
    return res;
}
