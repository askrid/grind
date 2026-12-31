// Parsing nested text: one function per grammar rule, one shared position.
//
// Use when:  calculators, nested brackets, k[...], JSON-like input.
// Each function eats exactly its own part and leaves `i` right after it.
// A stack does the same by hand; recursion is easier to extend live, because
// a new operator is a new line in one rule.
// Cost:      O(n), stack depth = nesting depth.
#pragma once
#include "../../leetcode.h"

// 224, 227, 772. Calculator with + - * / and parentheses, valid input.
//   expr   = term   { (+ or -) term }
//   term   = factor { (* or /) factor }     binds tighter: it is deeper
//   factor = number, or (expr), or -factor
struct Calculator {
    string s;
    size_t i = 0;

    long long calculate(const string& text) {
        s.clear();
        for (char c : text)
            if (c != ' ') s += c;
        i = 0;
        return expr();
    }

private:
    char peek() const { return i < s.size() ? s[i] : '\0'; }

    long long expr() {
        long long res = term();
        while (peek() == '+' || peek() == '-') {
            if (s[i++] == '+') res += term();
            else res -= term();
        }
        return res;
    }
    long long term() {
        long long res = factor();
        while (peek() == '*' || peek() == '/') {
            if (s[i++] == '*') res *= factor();
            else res /= factor();  // truncates toward zero
        }
        return res;
    }
    long long factor() {
        if (peek() == '-') {
            i++;
            return -factor();
        }
        if (peek() == '(') {
            i++;
            long long res = expr();
            i++;  // ')'
            return res;
        }
        long long num = 0;
        while (isdigit(peek())) num = num * 10 + (s[i++] - '0');
        return num;
    }
};

// 394. Decode "3[a2[c]]" = "accaccacc".
string decodeString(const string& s) {
    size_t i = 0;
    auto decode = [&](auto& self) -> string {
        string res;
        while (i < s.size() && s[i] != ']') {
            if (!isdigit(s[i])) {
                res += s[i++];
                continue;
            }
            int times = 0;
            while (isdigit(s[i])) times = times * 10 + (s[i++] - '0');
            i++;  // '['
            string inner = self(self);
            i++;  // ']'
            while (times--) res += inner;
        }
        return res;
    };
    return decode(decode);
}
