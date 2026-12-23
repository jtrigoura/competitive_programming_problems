#include <stdlib.h>

#include "leetcode.h"

// Two pointers n nodes apart: when the first reaches the end, the second is just before the target.
struct ListNode *removeNthFromEnd(struct ListNode *head, int n) {
    struct ListNode *first = head, *second = head;
    for (int i = 0; i < n; i++) first = first->next;

    if (!first) {
        struct ListNode *rest = head->next;
        free(head);
        return rest;
    }
    while (first->next) {
        first = first->next;
        second = second->next;
    }
    struct ListNode *target = second->next;
    second->next = target->next;
    free(target);
    return head;
}
