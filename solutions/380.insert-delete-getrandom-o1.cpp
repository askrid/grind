// @leet imports start
#include "../leetcode.h"
// @leet imports end

// @leet start
class RandomizedSet {
    vector<int> v; // vals
    unordered_map<int,int> m; // val->index
    mt19937 gen{random_device{}()};

public:
    RandomizedSet() {
        
    }
    
    bool insert(int val) {
        if (m.find(val) != m.end()) return false;
        v.push_back(val);
        m[val] = v.size()-1;
        return true;
    }
    
    bool remove(int val) {
        auto it = m.find(val);
        if (it == m.end()) return false;
        int idx = it->second;
        swap(v[idx], v[v.size()-1]);
        m[v[idx]] = idx;
        m.erase(it);
        v.pop_back();
        return true;
    }
    
    int getRandom() {
        return v[gen() % v.size()];
    }
};

/**
 * Your RandomizedSet object will be instantiated and called as such:
 * RandomizedSet* obj = new RandomizedSet();
 * bool param_1 = obj->insert(val);
 * bool param_2 = obj->remove(val);
 * int param_3 = obj->getRandom();
 */
// @leet end
