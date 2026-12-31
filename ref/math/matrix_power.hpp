// Matrix power: the n-th term of a linear recurrence in O(k^3 log n).
//
// Use when:  each term is a fixed linear combination of the previous k (or a
//            DP moves between k states the same way every step), and n is up to
//            10^18, so O(n) is too slow.
// How:       write one step as new = M * old. Then n steps are M^n, computed
//            by squaring like modPow.
// Also:      for an adjacency matrix A, A^n counts the walks of length n.
#pragma once
#include "../../leetcode.h"

const long long MATRIX_MOD = 1'000'000'007;
using Matrix = vector<vector<long long>>;

Matrix multiply(const Matrix& a, const Matrix& b) {
    int n = a.size(), m = b[0].size(), k = b.size();
    Matrix c(n, vector<long long>(m));
    for (int i = 0; i < n; i++)
        for (int x = 0; x < k; x++)
            for (int j = 0; j < m; j++)
                c[i][j] = (c[i][j] + a[i][x] * b[x][j]) % MATRIX_MOD;
    return c;
}

Matrix power(Matrix a, long long e) {
    int n = a.size();
    Matrix res(n, vector<long long>(n));
    for (int i = 0; i < n; i++) res[i][i] = 1;  // identity
    for (; e > 0; e /= 2) {
        if (e & 1) res = multiply(res, a);
        a = multiply(a, a);
    }
    return res;
}

// 509 / 70. (F(n+1), F(n)) = [[1, 1], [1, 0]] * (F(n), F(n-1))
long long fibonacci(long long n) { return power({{1, 1}, {1, 0}}, n)[0][1]; }
