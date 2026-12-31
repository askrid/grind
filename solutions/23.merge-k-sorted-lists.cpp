// @leet imports start
#include "../leetcode.h"
// @leet imports end

// @leet start
/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     ListNode *next;
 *     ListNode() : val(0), next(nullptr) {}
 *     ListNode(int x) : val(x), next(nullptr) {}
 *     ListNode(int x, ListNode *next) : val(x), next(next) {}
 * };
 */
class Solution {
public:
    ListNode* mergeKLists(vector<ListNode*>& lists) {
        int k = lists.size();
        auto cmp = [](ListNode *a, ListNode *b) {
            return a->val > b->val;
        };

        priority_queue<ListNode*,vector<ListNode*>,decltype(cmp)> minh(cmp);
        auto head = new ListNode();
        auto tail = head;

        for (ListNode *node : lists) {
            if (node != nullptr)
                minh.push(node);
        }

        while (!minh.empty()) {
            auto node = minh.top(); minh.pop();
            if (node->next != nullptr)
                minh.push(node->next);
            tail->next = node;
            tail = tail->next;
        }
        
        // delete dummy head
        tail = head->next;
        delete head;
        return tail;
    }
};
// @leet end
