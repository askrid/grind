// Number theory: gcd, modular arithmetic, primes, binomials.
//
// Modular rules: + - * work as usual (add MOD after a minus). Division does
// not: multiply by the inverse. For prime MOD, a^(MOD-2) is the inverse of a.
#pragma once
#include "../../leetcode.h"

const int MOD = 1'000'000'007;

// Euclid, O(log). The standard library has std::gcd and std::lcm.
long long gcdOf(long long a, long long b) { return b ? gcdOf(b, a % b) : a; }

// Square and multiply, O(log e). Read e in binary: a^13 = a^8 * a^4 * a^1.
long long modPow(long long a, long long e, long long mod = MOD) {
    long long res = 1 % mod;
    for (a %= mod; e > 0; e /= 2) {
        if (e & 1) res = res * a % mod;
        a = a * a % mod;
    }
    return res;
}

long long modInverse(long long a) { return modPow(a, MOD - 2); }

// 204. Sieve of Eratosthenes, O(n log log n). spf[x] = smallest prime factor
// of x; x is prime iff spf[x] == x. Start at p * p: smaller multiples already
// have a smaller factor.
vector<int> smallestPrimeFactors(int n) {
    vector<int> spf(n + 1);
    iota(spf.begin(), spf.end(), 0);
    for (int p = 2; (long long)p * p <= n; p++) {
        if (spf[p] != p) continue;
        for (int x = p * p; x <= n; x += p)
            if (spf[x] == x) spf[x] = p;
    }
    return spf;
}

// Prime factors in increasing order, by trial division: O(sqrt(n)). For many
// numbers, use spf: divide by spf[x] until 1, O(log x) each.
vector<long long> primeFactors(long long n) {
    vector<long long> res;
    for (long long p = 2; p * p <= n; p++) {
        while (n % p == 0) {
            res.push_back(p);
            n /= p;
        }
    }
    if (n > 1) res.push_back(n);  // at most one factor is above sqrt(n)
    return res;
}

// C(n, k) mod p in O(1) after O(n). For small n, Pascal's triangle is enough:
// C(n, k) = C(n-1, k-1) + C(n-1, k).
struct Binomial {
    vector<long long> fact, inv;  // k! and 1 / k!

    explicit Binomial(int n) : fact(n + 1, 1), inv(n + 1) {
        for (int i = 1; i <= n; i++) fact[i] = fact[i - 1] * i % MOD;
        inv[n] = modInverse(fact[n]);
        for (int i = n; i > 0; i--) inv[i - 1] = inv[i] * i % MOD;
    }
    long long choose(int n, int k) const {
        if (k < 0 || k > n) return 0;
        return fact[n] * inv[k] % MOD * inv[n - k] % MOD;
    }
};
