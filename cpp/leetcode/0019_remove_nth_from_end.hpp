#pragma once
#include "nodes.hpp"

// Two pointers n nodes apart: when the first reaches the end, the second is just before the target.
inline ListNode* removeNthFromEnd(ListNode* head, int n)
{
    ListNode* first = head;
    ListNode* second = head;
    for (int i = 0; i < n; ++i)
        first = first->next;

    if (!first) {
        ListNode* rest = head->next;
        delete head;
        return rest;
    }
    while (first->next) {
        first = first->next;
        second = second->next;
    }
    ListNode* target = second->next;
    second->next = target->next;
    delete target;
    return head;
}
