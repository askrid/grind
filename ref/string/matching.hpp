// Finding a pattern in a text in O(n + m): KMP and the Z-function.
//
// Border:   a proper prefix that is also a suffix. "abcab" has border "ab".
// pi[i]:    length of the longest border of s[0..i].
// KMP:      after a mismatch, the matched part ends with its border, so
//           continue from there and never move back in the text.
// Why O(n): the match length grows by at most 1 per character, and every
//           fallback shrinks it. It can't shrink more often than it grew.
// Bonus:    n - pi[n-1] is the shortest period; s is a repeated block iff that
//           divides n (459).
#pragma once
#include "../../leetcode.h"

vector<int> prefixFunction(const string& s) {
    vector<int> pi(s.size());
    for (int i = 1, len = 0; i < (int)s.size(); i++) {
        while (len > 0 && s[i] != s[len]) len = pi[len - 1];
        if (s[i] == s[len]) len++;
        pi[i] = len;
    }
    return pi;
}

// 28. Start of every match, overlapping ones too. The pattern isn't empty.
vector<int> kmpSearch(const string& text, const string& pat) {
    vector<int> pi = prefixFunction(pat), res;
    int m = pat.size();
    for (int i = 0, len = 0; i < (int)text.size(); i++) {
        while (len > 0 && text[i] != pat[len]) len = pi[len - 1];
        if (text[i] == pat[len]) len++;
        if (len == m) {
            res.push_back(i - m + 1);
            len = pi[len - 1];  // keep going from the border
        }
    }
    return res;
}

// z[i] = how many characters s and s[i..] have in common at the start.
// [l, r) is the match that reaches furthest right. Inside it, s[i..] looks
// like s[i-l..], so start from z[i-l] instead of 0.
// Search: matches are where z of (pattern + '#' + text) equals m.
vector<int> zFunction(const string& s) {
    int n = s.size();
    vector<int> z(n, n);  // z[0] = n
    for (int i = 1, l = 0, r = 0; i < n; i++) {
        z[i] = i < r ? min(r - i, z[i - l]) : 0;
        while (i + z[i] < n && s[z[i]] == s[i + z[i]]) z[i]++;
        if (i + z[i] > r) l = i, r = i + z[i];
    }
    return z;
}
