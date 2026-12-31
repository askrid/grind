// Binary search: find where a yes/no condition flips from false to true.
//
// Use when:  the array is sorted, OR you can check a candidate answer x and
//            "x works" implies "x + 1 works" (binary search on the answer).
//            Typical wording: minimize the maximum, smallest speed/capacity.
// Invariant: everything before lo is false, everything from hi on is true.
//            The loop ends with lo == hi, the first true.
// Cost:      O(log range) checks.
// Real numbers: loop a fixed 100 times instead of comparing lo and hi.
#pragma once
#include "../../leetcode.h"

// First x in [lo, hi) with ok(x), or hi if there is none.
template <class Pred>
long long firstTrue(long long lo, long long hi, Pred ok) {
    while (lo < hi) {
        long long mid = lo + (hi - lo) / 2;  // no overflow, rounds down
        if (ok(mid)) hi = mid;
        else lo = mid + 1;
    }
    return lo;
}

int lowerBound(const vector<int>& a, int x) {  // first index with a[i] >= x
    return firstTrue(0, a.size(), [&](int i) { return a[i] >= x; });
}

int upperBound(const vector<int>& a, int x) {  // first index with a[i] > x
    return firstTrue(0, a.size(), [&](int i) { return a[i] > x; });
}

// 875. Koko: smallest speed that finishes all piles within h hours.
int minEatingSpeed(const vector<int>& piles, int h) {
    auto finishes = [&](long long speed) {
        long long hours = 0;
        for (int p : piles) hours += (p + speed - 1) / speed;  // ceil
        return hours <= h;
    };
    return firstTrue(1, ranges::max(piles), finishes);  // max always works
}

// 33. Search in a rotated sorted array (distinct values), -1 if absent.
// One half around mid is always sorted: check whether target lies in it.
int searchRotated(const vector<int>& a, int target) {
    int l = 0, r = (int)a.size() - 1;
    while (l <= r) {
        int mid = l + (r - l) / 2;
        if (a[mid] == target) return mid;
        if (a[l] <= a[mid]) {  // left half is sorted
            if (a[l] <= target && target < a[mid]) r = mid - 1;
            else l = mid + 1;
        } else {
            if (a[mid] < target && target <= a[r]) l = mid + 1;
            else r = mid - 1;
        }
    }
    return -1;
}
