// @leet imports start
#include "../leetcode.h"
// @leet imports end

// @leet start
class FreqStack {
    unordered_map<int,int> freq; // v->f
    unordered_map<int,vector<int>> group; // f->vs in push order
    int maxf = 0;
public:
    FreqStack() {
    }
    
    void push(int val) {
        maxf = max(maxf, ++freq[val]);
        group[freq[val]].push_back(val);
    }
    
    int pop() {
        int v = group[maxf].back(); group[maxf].pop_back();
        if (group[maxf].empty()) group.erase(maxf--);
        freq[v]--;
        return v;
    }
};

/**
 * Your FreqStack object will be instantiated and called as such:
 * FreqStack* obj = new FreqStack();
 * obj->push(val);
 * int param_2 = obj->pop();
 */
// @leet end
