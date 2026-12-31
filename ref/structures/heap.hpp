// Binary heap, indexed heap (decrease-key), and the two-heap median.
//
// Layout:     a complete tree in an array: parent (i-1)/2, children 2i+1, 2i+2.
// Invariant:  parent <= child, so the minimum is a[0].
// Cost:       push/pop O(log n), top O(1), build O(n).
// Build O(n): sift down from the last parent to the root. Half of the nodes
//             are leaves and cost nothing, a quarter move at most 1 level, an
//             eighth at most 2, ... and that sum is O(n).
#pragma once
#include "../../leetcode.h"

struct MinHeap {
    vector<int> a;

    MinHeap() = default;
    explicit MinHeap(vector<int> v) : a(std::move(v)) {
        for (int i = size() / 2 - 1; i >= 0; i--) siftDown(i);
    }

    int size() const { return a.size(); }
    bool empty() const { return a.empty(); }
    int top() const { return a[0]; }

    void push(int x) {
        a.push_back(x);
        siftUp(size() - 1);
    }
    void pop() {
        a[0] = a.back();
        a.pop_back();
        if (!empty()) siftDown(0);
    }

private:
    void siftUp(int i) {
        while (i > 0 && a[i] < a[(i - 1) / 2]) {
            swap(a[i], a[(i - 1) / 2]);
            i = (i - 1) / 2;
        }
    }
    void siftDown(int i) {
        while (2 * i + 1 < size()) {
            int c = 2 * i + 1;
            if (c + 1 < size() && a[c + 1] < a[c]) c++;  // smaller child
            if (a[i] <= a[c]) return;
            swap(a[i], a[c]);
            i = c;
        }
    }
};

// Heap of ids 0..n-1 whose keys can change while they are inside. pos[id]
// tells where an id sits, so its new key can be sifted from there.
// Extra invariant: heap[pos[id]] == id; every move goes through place().
struct IndexedHeap {
    vector<int> heap, pos;  // pos[id] = -1 if id is not in the heap
    vector<long long> key;

    explicit IndexedHeap(int n) : pos(n, -1), key(n) {}

    bool empty() const { return heap.empty(); }
    bool contains(int id) const { return pos[id] != -1; }
    int top() const { return heap[0]; }

    void push(int id, long long k) {
        key[id] = k;
        heap.push_back(id);
        siftUp(heap.size() - 1);
    }
    void decreaseKey(int id, long long k) {  // needs k <= key[id]
        key[id] = k;
        siftUp(pos[id]);
    }
    int pop() {
        int id = heap[0], last = heap.back();
        heap.pop_back();
        pos[id] = -1;
        if (!heap.empty()) {
            heap[0] = last;
            siftDown(0);
        }
        return id;
    }

private:
    void place(int i, int id) {
        heap[i] = id;
        pos[id] = i;
    }
    void siftUp(int i) {  // move the others down, then place id once
        int id = heap[i];
        while (i > 0 && key[id] < key[heap[(i - 1) / 2]]) {
            place(i, heap[(i - 1) / 2]);
            i = (i - 1) / 2;
        }
        place(i, id);
    }
    void siftDown(int i) {
        int id = heap[i], n = heap.size();
        while (2 * i + 1 < n) {
            int c = 2 * i + 1;
            if (c + 1 < n && key[heap[c + 1]] < key[heap[c]]) c++;
            if (key[id] <= key[heap[c]]) break;
            place(i, heap[c]);
            i = c;
        }
        place(i, id);
    }
};

// 295. Median of a stream. `low` is a max-heap with the smaller half, `high` a
// min-heap with the larger half; low has the same size or one more.
struct MedianFinder {
    priority_queue<int> low;
    priority_queue<int, vector<int>, greater<>> high;

    void addNum(int x) {
        low.push(x);
        high.push(low.top());  // through low, so high gets the largest of it
        low.pop();
        if (high.size() > low.size()) {
            low.push(high.top());
            high.pop();
        }
    }
    double findMedian() const {
        if (low.size() > high.size()) return low.top();
        return ((double)low.top() + high.top()) / 2;
    }
};
