// Palindromic substrings: expand around centers, and Manacher.
//
// A palindrome has a center: a character (odd length) or a gap (even length).
// Expanding from all 2n - 1 centers is O(n^2) with O(1) space, and usually
// enough. Manacher does the same in O(n).
#pragma once
#include "../../leetcode.h"

// 5. Longest palindromic substring, O(n^2).
string longestPalindrome(const string& s) {
    int n = s.size(), start = 0, best = 0;
    for (int center = 0; center < 2 * n - 1; center++) {
        int l = center / 2, r = l + center % 2;
        while (l >= 0 && r < n && s[l] == s[r]) l--, r++;
        if (r - l - 1 > best) {
            best = r - l - 1;
            start = l + 1;
        }
    }
    return s.substr(start, best);
}

// Manacher. Put '|' between all characters, so every palindrome has odd
// length: "aba" -> "|a|b|a|". rad[i] = radius around i in that string, which
// is the length of the palindrome in s.
// [.., right) is the palindrome reaching furthest right, around `mid`. Inside
// it, i mirrors 2 * mid - i, so start from the mirror's radius instead of 0.
vector<int> manacher(const string& s) {
    string t = "|";
    for (char c : s) (t += c) += '|';
    int n = t.size();
    vector<int> rad(n);
    for (int i = 0, mid = 0, right = 0; i < n; i++) {
        if (i < right) rad[i] = min(right - i, rad[2 * mid - i]);
        while (i - rad[i] - 1 >= 0 && i + rad[i] + 1 < n &&
               t[i - rad[i] - 1] == t[i + rad[i] + 1])
            rad[i]++;
        if (i + rad[i] > right) mid = i, right = i + rad[i];
    }
    return rad;
}

// 647. Number of palindromic substrings: a center with length L contains
// palindromes of length L, L - 2, ..., so (L + 1) / 2 of them.
long long countPalindromes(const string& s) {
    long long res = 0;
    for (int len : manacher(s)) res += (len + 1) / 2;
    return res;
}
