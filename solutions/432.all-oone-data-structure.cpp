// @leet imports start
#include "../leetcode.h"
// @leet imports end

// @leet start
class AllOne {
    unordered_map<string,list<int>::iterator> count; // key->clist node
    unordered_map<int,unordered_set<string>> group; // count->keys
    list<int> clist; // ordered list of counts

public:
    AllOne() {
        
    }
    
    void inc(string key) {
        auto it = count.find(key);
        if (it == count.end()) {
            if (clist.empty() || clist.front() != 1) clist.push_front(1);
            count[key] = clist.begin();
            group[1].insert(key);
        } else {
            auto node = it->second;
            // prepare the next node
            if (next(node) == clist.end() || *next(node) != *node+1)
                clist.insert(next(node), *node+1);
            count[key] = next(node);
            group[*node].erase(key); group[*node+1].insert(key);
            if (group[*node].empty()) {
                group.erase(*node);
                clist.erase(node);
            }
        }
    }
    
    void dec(string key) {
        auto node = count.find(key)->second;
        if (*node == 1) {
            count.erase(key);
            group[1].erase(key);
            if (group[1].empty()) {
                group.erase(1);
                clist.erase(node);
            }
        } else {
            // prepare the prev node
            if (node == clist.begin() || *prev(node) != *node-1)
                clist.insert(node, *node-1);
            count[key] = prev(node);
            group[*node].erase(key); group[*node-1].insert(key);
            if (group[*node].empty()) {
                group.erase(*node);
                clist.erase(node);
            }
        }
    }
    
    string getMaxKey() {
        if (clist.empty()) return "";
        return *group[clist.back()].begin();
    }
    
    string getMinKey() {
        if (clist.empty()) return "";
        return *group[clist.front()].begin();
    }
};

/**
 * Your AllOne object will be instantiated and called as such:
 * AllOne* obj = new AllOne();
 * obj->inc(key);
 * obj->dec(key);
 * string param_3 = obj->getMaxKey();
 * string param_4 = obj->getMinKey();
 */
// @leet end
