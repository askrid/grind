// Rolling hash: compare any two substrings in O(1) after O(n) work.
//
// The string is read as a number in some base, modulo a prime. The hash of
// s[l, r) comes from two prefix hashes, exactly like a range sum.
// Use when:  you compare many substrings: longest duplicate substring (1044,
//            with binary search on the length), distinct substrings.
// Collisions: with mod 2^61 - 1 and a random base, about n / 2^61 per
//            comparison. A 32-bit modulus is too small: among 10^5 substrings
//            some pair is likely to collide (birthday paradox).
#pragma once
#include "../../leetcode.h"

struct RollingHash {
    static constexpr long long MOD = (1LL << 61) - 1;
    static inline const long long BASE =
        mt19937_64(random_device{}())() % (MOD - 256) + 256;
    vector<long long> h{0}, pow{1};  // h[i] = hash of the first i characters

    explicit RollingHash(const string& s) {
        for (unsigned char c : s) {
            h.push_back((mul(h.back(), BASE) + c) % MOD);
            pow.push_back(mul(pow.back(), BASE));
        }
    }
    long long get(int l, int r) const {  // hash of s[l, r)
        return (h[r] - mul(h[l], pow[r - l]) + MOD) % MOD;
    }

private:
    static long long mul(long long a, long long b) {
        return (__int128)a * b % MOD;
    }
};

// 1044. Longest substring that appears twice. If length L works, so does
// L - 1, so binary search on L and look for a repeated hash.
string longestDupSubstring(const string& s) {
    int n = s.size();
    RollingHash hash(s);
    auto findDup = [&](int len) {  // start of a repeated window, or -1
        unordered_set<long long> seen;
        for (int i = 0; i + len <= n; i++)
            if (!seen.insert(hash.get(i, i + len)).second) return i;
        return -1;
    };
    int lo = 0, hi = n;  // lo works, hi doesn't
    while (hi - lo > 1) {
        int mid = (lo + hi) / 2;
        if (findDup(mid) != -1) lo = mid;
        else hi = mid;
    }
    return lo == 0 ? "" : s.substr(findDup(lo), lo);
}
