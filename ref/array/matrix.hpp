// Matrix walks. No algorithm to find here: the test is clean indexing.
//
// Name the borders (top, bottom, left, right) or the transformation, say it
// out loud, then code it. Always try 1 x n and n x 1.
#pragma once
#include "../../leetcode.h"

// 48. Rotate a square 90 degrees clockwise = transpose, then mirror each row.
// Counterclockwise: transpose, then reverse the order of the rows.
void rotateClockwise(vector<vector<int>>& a) {
    int n = a.size();
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++) swap(a[i][j], a[j][i]);
    for (auto& row : a) ranges::reverse(row);
}

// 54. Spiral order: walk one border, then shrink it.
vector<int> spiralOrder(const vector<vector<int>>& a) {
    vector<int> res;
    int top = 0, bottom = (int)a.size() - 1;
    int left = 0, right = (int)a[0].size() - 1;
    while (top <= bottom && left <= right) {
        for (int j = left; j <= right; j++) res.push_back(a[top][j]);
        top++;
        for (int i = top; i <= bottom; i++) res.push_back(a[i][right]);
        right--;
        if (top > bottom || left > right) break;  // a single row or column
        for (int j = right; j >= left; j--) res.push_back(a[bottom][j]);
        bottom--;
        for (int i = bottom; i >= top; i--) res.push_back(a[i][left]);
        left++;
    }
    return res;
}

// 73. Zero the row and column of every 0, in O(1) space. Row 0 and column 0
// are the notes. a[0][0] can only speak for row 0, so column 0 gets a flag.
void setZeroes(vector<vector<int>>& a) {
    int n = a.size(), m = a[0].size();
    bool firstCol = false;
    for (int i = 0; i < n; i++) {
        if (a[i][0] == 0) firstCol = true;
        for (int j = 1; j < m; j++)
            if (a[i][j] == 0) a[i][0] = a[0][j] = 0;
    }
    for (int i = n - 1; i >= 0; i--) {  // backwards: row 0 is read until last
        for (int j = 1; j < m; j++)
            if (a[i][0] == 0 || a[0][j] == 0) a[i][j] = 0;
        if (firstCol) a[i][0] = 0;
    }
}

// 240. Search when rows and columns are both sorted: start top right. Too big
// rules out the column, too small rules out the row. O(n + m).
bool searchMatrix(const vector<vector<int>>& a, int target) {
    int i = 0, j = (int)a[0].size() - 1;
    while (i < (int)a.size() && j >= 0) {
        if (a[i][j] == target) return true;
        if (a[i][j] > target) j--;
        else i++;
    }
    return false;
}
