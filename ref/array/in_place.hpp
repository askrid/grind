// O(1) extra space: let the array itself hold the bookkeeping.
//
// Use when:  the problem asks for constant space, or says values are 1..n:
//            then value v belongs at index v - 1, a free hash map.
// Cost:      O(n) time, O(1) space.
#pragma once
#include "../../leetcode.h"

// 189. Rotate right by k: reverse everything, then each part.
void rotateRight(vector<int>& a, int k) {
    if (a.empty()) return;
    k %= a.size();
    ranges::reverse(a);
    reverse(a.begin(), a.begin() + k);
    reverse(a.begin() + k, a.end());
}

// 31. Next permutation in sorted order; the last one wraps to the first.
// Raise the rightmost value that can still grow, by as little as possible,
// and make everything after it as small as possible.
void nextPermutation(vector<int>& a) {
    if (a.empty()) return;
    int n = a.size(), i = n - 2;
    while (i >= 0 && a[i] >= a[i + 1]) i--;  // a[i+1..] is non-increasing
    if (i >= 0) {
        int j = n - 1;
        while (a[j] <= a[i]) j--;  // the smallest value larger than a[i]
        swap(a[i], a[j]);
    }
    reverse(a.begin() + i + 1, a.end());
}

// 41. Smallest positive number that is missing. It is at most n + 1, so only
// 1..n matter: put each v at index v - 1, then find the first wrong place.
// Each swap puts one value where it belongs, so the inner loop is O(n) total.
int firstMissingPositive(vector<int> a) {
    int n = a.size();
    for (int i = 0; i < n; i++)
        while (a[i] >= 1 && a[i] <= n && a[a[i] - 1] != a[i])
            swap(a[i], a[a[i] - 1]);
    for (int i = 0; i < n; i++)
        if (a[i] != i + 1) return i + 1;
    return n + 1;
}

// 169. Majority element, in more than half of the places (Boyer-Moore).
// Each vote against cancels one vote for; a majority can't be cancelled out.
// If a majority is not guaranteed, count the candidate once more.
int majorityElement(const vector<int>& a) {
    int candidate = 0, votes = 0;
    for (int x : a) {
        if (votes == 0) candidate = x;
        votes += x == candidate ? 1 : -1;
    }
    return candidate;
}
