#include "problems.h"

#include <stdlib.h>

struct ListNode *add_two_numbers(const struct ListNode *a, const struct ListNode *b) {
    struct ListNode *head = NULL;
    struct ListNode **tail = &head;
    int carry = 0;

    while (a != NULL || b != NULL || carry != 0) {
        int sum = carry;
        if (a != NULL) {
            sum += a->val;
            a = a->next;
        }
        if (b != NULL) {
            sum += b->val;
            b = b->next;
        }
        struct ListNode *node = malloc(sizeof *node);
        if (node == NULL) {
            free_list(head);
            return NULL;
        }
        node->val = sum % 10;
        node->next = NULL;
        carry = sum / 10;
        *tail = node;
        tail = &node->next;
    }
    return head;
}

void free_list(struct ListNode *list) {
    while (list != NULL) {
        struct ListNode *next = list->next;
        free(list);
        list = next;
    }
}
