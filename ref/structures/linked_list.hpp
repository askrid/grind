// Singly linked list: the building blocks behind most list problems.
//
// Dummy head:   use one whenever the first node may change.
// Slow/fast:    fast moves two steps, so slow is halfway when fast ends.
// Before you overwrite a `next`, save it.
#pragma once
#include "../../leetcode.h"

// 206. Reverse.
ListNode* reverseList(ListNode* head) {
    ListNode* prev = nullptr;
    while (head) {
        ListNode* next = head->next;
        head->next = prev;
        prev = head;
        head = next;
    }
    return prev;
}

// 21. Merge two sorted lists.
ListNode* mergeTwoLists(ListNode* a, ListNode* b) {
    ListNode dummy;
    ListNode* tail = &dummy;
    while (a && b) {
        ListNode*& smaller = a->val <= b->val ? a : b;
        tail = tail->next = smaller;
        smaller = smaller->next;
    }
    tail->next = a ? a : b;
    return dummy.next;
}

// 148. Merge sort. O(n log n) time, O(log n) stack. Starting fast one node
// ahead makes slow stop at the END of the first half, where we cut.
ListNode* sortList(ListNode* head) {
    if (!head || !head->next) return head;
    ListNode *slow = head, *fast = head->next;
    while (fast && fast->next) {
        slow = slow->next;
        fast = fast->next->next;
    }
    ListNode* second = slow->next;
    slow->next = nullptr;
    return mergeTwoLists(sortList(head), sortList(second));
}

// 142. Node where a cycle starts, or nullptr. Say the cycle starts s steps
// from head and they meet m steps into it. Fast walked twice as far, so
// s + m is a multiple of the cycle length: s more steps from the meeting
// point end at the start, and so do s steps from head.
ListNode* detectCycle(ListNode* head) {
    ListNode *slow = head, *fast = head;
    while (fast && fast->next) {
        slow = slow->next;
        fast = fast->next->next;
        if (slow != fast) continue;
        while (head != slow) {
            head = head->next;
            slow = slow->next;
        }
        return head;
    }
    return nullptr;
}

// 19. Remove the n-th node from the end: keep two pointers n nodes apart.
ListNode* removeNthFromEnd(ListNode* head, int n) {
    ListNode dummy(0, head);
    ListNode *lead = head, *before = &dummy;
    while (n--) lead = lead->next;
    while (lead) {
        lead = lead->next;
        before = before->next;
    }
    before->next = before->next->next;  // the caller owns the removed node
    return dummy.next;
}

// 25. Reverse every full group of k nodes.
ListNode* reverseKGroup(ListNode* head, int k) {
    ListNode dummy(0, head);
    ListNode* before = &dummy;  // last node of the finished part
    while (true) {
        ListNode* last = before;
        for (int i = 0; i < k && last; i++) last = last->next;
        if (!last) return dummy.next;  // fewer than k left

        ListNode *first = before->next, *after = last->next;
        ListNode *prev = after, *cur = first;  // first will point to after
        while (cur != after) {
            ListNode* next = cur->next;
            cur->next = prev;
            prev = cur;
            cur = next;
        }
        before->next = last;
        before = first;
    }
}
