// Trie (prefix tree), and a binary trie for maximum XOR.
//
// Use when:  many strings share prefixes: autocomplete, prefix counts, word
//            search over a dictionary (212).
// Layout:    nodes in one vector, children as indices. No pointers to free.
// Cost:      O(length) per operation, up to 26 ints per character stored.
#pragma once
#include "../../leetcode.h"

struct Trie {  // lowercase letters
    struct Node {
        array<int, 26> next{};  // 0 = no child: the root is never a child
        int pass = 0;           // words that go through this node
        int end = 0;            // words that end here
    };
    vector<Node> nodes{Node()};  // nodes[0] = root

    void insert(const string& s) {
        int u = 0;
        nodes[u].pass++;
        for (char ch : s) {
            int c = ch - 'a';
            if (!nodes[u].next[c]) {
                nodes[u].next[c] = nodes.size();  // before the vector grows
                nodes.emplace_back();
            }
            u = nodes[u].next[c];
            nodes[u].pass++;
        }
        nodes[u].end++;
    }
    void erase(const string& s) {  // needs count(s) > 0
        int u = 0;
        nodes[u].pass--;
        for (char ch : s) {
            u = nodes[u].next[ch - 'a'];
            nodes[u].pass--;
        }
        nodes[u].end--;
    }
    int count(const string& s) const {
        int u = walk(s);
        return u < 0 ? 0 : nodes[u].end;
    }
    int countPrefix(const string& s) const {
        int u = walk(s);
        return u < 0 ? 0 : nodes[u].pass;
    }

private:
    int walk(const string& s) const {  // node reached by s, or -1
        int u = 0;
        for (char ch : s) {
            u = nodes[u].next[ch - 'a'];
            if (!u) return -1;
        }
        return u;
    }
};

// 421. Maximum XOR. Store numbers from the highest bit down. For a query, go
// to the opposite bit whenever it exists: one high bit is worth more than all
// the lower bits together, so this greedy is optimal.
struct XorTrie {  // values in [0, 2^31)
    vector<array<int, 2>> next{{0, 0}};

    void insert(int x) {
        int u = 0;
        for (int b = 30; b >= 0; b--) {
            int c = x >> b & 1;
            if (!next[u][c]) {
                next[u][c] = next.size();
                next.push_back({0, 0});
            }
            u = next[u][c];
        }
    }
    int maxXor(int x) const {  // needs at least one insert
        int u = 0, res = 0;
        for (int b = 30; b >= 0; b--) {
            int c = x >> b & 1;
            if (next[u][!c]) {
                res |= 1 << b;
                u = next[u][!c];
            } else {
                u = next[u][c];
            }
        }
        return res;
    }
};
