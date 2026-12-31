// @leet imports start
#include "../leetcode.h"
// @leet imports end

// @leet start

struct TrieNode {
    TrieNode *children[26]{};
    string word;
};

class Solution {
    vector<string> found;
    int m, n;

    void dfs(vector<vector<char>>& b, int i, int j, TrieNode *par) {
        char c = b[i][j];
        if (!par->children[c-'a'])
            return;

        auto cur = par->children[c-'a'];
        if (!cur->word.empty()) {
            found.push_back(cur->word);
            cur->word.clear();
        }
        
        static const int di[4]{0,1,0,-1}, dj[4]{1,0,-1,0};
        b[i][j] = '#';
        for (int k = 0; k < 4; k++) {
            int i2 = i + di[k], j2 = j + dj[k];
            if (i2 >= 0 && i2 < m && j2 >= 0 && j2 < n && b[i2][j2] != '#')
                dfs(b, i2, j2, cur);
        }
        b[i][j] = c;

        bool prune = cur->word.empty();
        for (TrieNode *child : cur->children) {
            if (child) {
                prune = false;
                break;
            }
        }
        if (prune) {
            delete cur;
            par->children[c-'a'] = nullptr;
        }
    }

public:
    vector<string> findWords(vector<vector<char>>& board, vector<string>& words) {
        TrieNode root;
        for (string &w : words) {
            TrieNode *cur = &root;
            for (char c : w) {
                if (!cur->children[c-'a'])
                    cur->children[c-'a'] = new TrieNode();
                cur = cur->children[c-'a'];
            }
            cur->word = w;
        }

        m = board.size();
        n = board[0].size();

        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                dfs(board, i, j, &root);
            }
        }
        return found;
    }
};
// @leet end
