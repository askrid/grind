// @leet imports start
#include "../leetcode.h"
// @leet imports end

// @leet start
class LRUCache {
    using Node = pair<int,int>; // <Key,Value>
    unordered_map<int,list<Node>::iterator> m; // key->Node
    list<Node> l;
    int cap = 0;

public:
    LRUCache(int capacity): cap(capacity) {}

    int get(int key) {
        auto mit = m.find(key);
        if (mit == m.end())
            return -1;
        auto it = (*mit).second; // cf) mit={key,Node}
        l.splice(l.begin(), l, it);
        return (*it).second;
    }
    
    void put(int key, int value) {
        auto mit = m.find(key);
        // key exists: update and splice
        if (mit != m.end()) {
            auto it = (*mit).second;
            it->second = value;
            l.splice(l.begin(), l, it);
        } else {
            // new key: check capacity and push front
            if (m.size() == cap) {
                m.erase(l.back().first);
                l.pop_back();
            }
            l.emplace_front(key, value);
            m[key] = l.begin();
        }
    }
};

/**
 * Your LRUCache object will be instantiated and called as such:
 * LRUCache* obj = new LRUCache(capacity);
 * int param_1 = obj->get(key);
 * obj->put(key,value);
 */
// @leet end
