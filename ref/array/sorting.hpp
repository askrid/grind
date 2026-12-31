// Sorting and selection by hand.
//
//               time                      extra space   stable
// merge sort    O(n log n)                O(n)          yes
// quick sort    O(n log n) expected       O(log n)      no
// heap sort     O(n log n)                O(1)          no
// radix sort    O(n * bytes)              O(n)          yes
// quickselect   O(n) expected             O(1)          -
//
// Comparison sorts can't beat O(n log n): n! orders need log2(n!) yes/no
// answers. Radix sort beats it because it doesn't compare.
#pragma once
#include "../../leetcode.h"

// Sorts a[l, r) and returns the number of inversions (i < j, a[i] > a[j]).
// Taking from the right half jumps over everything left in the left half.
long long mergeSort(vector<int>& a, vector<int>& tmp, int l, int r) {
    if (r - l <= 1) return 0;
    int m = l + (r - l) / 2;
    long long inv = mergeSort(a, tmp, l, m) + mergeSort(a, tmp, m, r);
    int i = l, j = m;
    for (int k = l; k < r; k++) {
        if (j == r || (i < m && a[i] <= a[j])) {  // <= keeps it stable
            tmp[k] = a[i++];
        } else {
            tmp[k] = a[j++];
            inv += m - i;
        }
    }
    copy(tmp.begin() + l, tmp.begin() + r, a.begin() + l);
    return inv;
}

// Dutch national flag (75. Sort Colors) around a random pivot of a[l, r).
// Returns {i, j}:  [l, i) < pivot,  [i, j) == pivot,  [j, r) > pivot.
// Random pivot: no input is always bad. Three parts: duplicates are cheap.
pair<int, int> partition3(vector<int>& a, int l, int r) {
    static mt19937 rng(1);
    int pivot = a[l + rng() % (r - l)];
    int i = l, j = r, k = l;
    while (k < j) {
        if (a[k] < pivot) swap(a[k++], a[i++]);
        else if (a[k] > pivot) swap(a[k], a[--j]);  // a[k] is new, stay
        else k++;
    }
    return {i, j};
}

void quickSort(vector<int>& a, int l, int r) {
    if (r - l <= 1) return;
    auto [i, j] = partition3(a, l, r);
    quickSort(a, l, i);
    quickSort(a, j, r);
}

// 215. k-th smallest (0-indexed): quick sort that enters only one side.
// n + n/2 + n/4 + ... = O(n) expected.
int quickSelect(vector<int> a, int k) {
    int l = 0, r = a.size();
    while (true) {
        auto [i, j] = partition3(a, l, r);
        if (k < i) r = i;
        else if (k >= j) l = j;
        else return a[k];
    }
}

// Max-heap in place: build in O(n), then move the max to the end n times.
void heapSort(vector<int>& a) {
    auto siftDown = [&](int i, int n) {
        while (2 * i + 1 < n) {
            int c = 2 * i + 1;
            if (c + 1 < n && a[c + 1] > a[c]) c++;
            if (a[i] >= a[c]) return;
            swap(a[i], a[c]);
            i = c;
        }
    };
    int n = a.size();
    for (int i = n / 2 - 1; i >= 0; i--) siftDown(i, n);
    for (int end = n - 1; end > 0; end--) {
        swap(a[0], a[end]);
        siftDown(0, end);
    }
}

// LSD radix sort, one counting sort per byte, lowest byte first. Each pass is
// stable, so ties keep the order of the lower bytes.
void radixSort(vector<int>& a) {
    vector<int> out(a.size());
    for (int shift = 0; shift < 32; shift += 8) {
        // Flipping the sign bit puts negative numbers first.
        auto byteOf = [&](int x) {
            return ((unsigned)x ^ 0x80000000u) >> shift & 255;
        };
        array<int, 257> start{};
        for (int x : a) start[byteOf(x) + 1]++;
        partial_sum(start.begin(), start.end(), start.begin());
        for (int x : a) out[start[byteOf(x)]++] = x;
        swap(a, out);
    }
}
