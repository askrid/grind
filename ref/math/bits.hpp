// Bit manipulation.
//
//   x >> i & 1       bit i               x & (x - 1)     clear the lowest 1
//   x | 1 << i       set bit i           x & -x          only the lowest 1
//   x & ~(1 << i)    clear bit i         x ^ (1 << i)    flip bit i
//   a & b, a | b, a & ~b                 sets: intersection, union, difference
//   (a & b) == b                         b is a subset of a
//
// C++20 <bit>, for unsigned types: popcount, countr_zero (index of the lowest
// 1), bit_width (floor(log2 x) + 1), bit_floor, bit_ceil, has_single_bit.
// XOR: a ^ a = 0 and order doesn't matter, so pairs cancel out.
// Pitfall: == binds tighter than &, so write (x & 1) == 0.
// For 64 bits write 1LL << i.
#pragma once
#include "../../leetcode.h"

// 338. Bits of every number up to n: x has one more than x without its
// lowest 1.
vector<int> countBits(int n) {
    vector<int> bits(n + 1);
    for (int x = 1; x <= n; x++) bits[x] = bits[x & (x - 1)] + 1;
    return bits;
}

// 260. Two numbers appear once, all others twice. The XOR of everything is
// a ^ b. Any 1 in it is a bit where they differ: split the numbers by it.
pair<int, int> twoSingles(const vector<int>& nums) {
    unsigned x = 0;
    for (int v : nums) x ^= v;
    unsigned diff = x & -x;
    int a = 0, b = 0;
    for (int v : nums) (v & diff ? a : b) ^= v;
    return {a, b};
}

// 137. One number appears once, all others three times: count each bit mod 3.
int singleAmongTriples(const vector<int>& nums) {
    unsigned res = 0;
    for (int i = 0; i < 32; i++) {
        int cnt = 0;
        for (int v : nums) cnt += v >> i & 1;
        if (cnt % 3) res |= 1u << i;
    }
    return res;
}

// All submasks of mask, largest first, without 0.
vector<int> submasks(int mask) {
    vector<int> res;
    for (int sub = mask; sub > 0; sub = (sub - 1) & mask) res.push_back(sub);
    return res;
}

// All n-bit masks with exactly k ones, increasing (Gosper's hack), k >= 1.
// Next: move the top of the lowest block of ones up by one, and pack the rest
// of that block at the bottom.
vector<int> masksWithKBits(int n, int k) {
    vector<int> res;
    for (long long mask = (1LL << k) - 1; mask < 1LL << n;) {
        res.push_back(mask);
        long long low = mask & -mask, up = mask + low;
        mask = up | ((mask ^ up) / low >> 2);
    }
    return res;
}
