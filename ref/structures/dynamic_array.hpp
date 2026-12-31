// Dynamic array (what std::vector does).
//
// Growth:    double the capacity when full. n pushes copy at most
//            1 + 2 + 4 + ... + n < 2n elements, so push is O(1) amortized.
//            Growing by a constant instead would cost O(n^2) in total.
// Cost:      index O(1), push/pop at the end O(1), insert/erase inside O(n).
// Shrinking: do it at 1/4 full, not 1/2. Otherwise push, pop, push, pop at the
//            boundary copies everything each time. (std::vector never shrinks.)
// Unlike std::vector, this default-constructs the unused slots.
#pragma once
#include "../../leetcode.h"

template <class T>
class DynamicArray {
    unique_ptr<T[]> data;
    int sz = 0, cap = 0;

    void grow() {
        cap = max(1, 2 * cap);
        auto bigger = make_unique<T[]>(cap);
        move(data.get(), data.get() + sz, bigger.get());
        data = std::move(bigger);
    }

public:
    DynamicArray() = default;
    DynamicArray(const DynamicArray& o)
        : data(make_unique<T[]>(o.sz)), sz(o.sz), cap(o.sz) {
        copy(o.data.get(), o.data.get() + sz, data.get());
    }
    DynamicArray& operator=(DynamicArray o) {  // by value: copy, then swap
        swap(data, o.data);
        swap(sz, o.sz);
        swap(cap, o.cap);
        return *this;
    }

    int size() const { return sz; }
    int capacity() const { return cap; }
    T& operator[](int i) { return data[i]; }
    const T& operator[](int i) const { return data[i]; }

    void push_back(T x) {  // by value, so v.push_back(v[0]) survives grow()
        if (sz == cap) grow();
        data[sz++] = std::move(x);
    }
    void pop_back() { sz--; }

    void insert(int i, T x) {
        push_back(std::move(x));
        rotate(data.get() + i, data.get() + sz - 1, data.get() + sz);
    }
    void erase(int i) {
        move(data.get() + i + 1, data.get() + sz, data.get() + i);
        sz--;
    }
};
