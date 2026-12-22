#ifndef PROBLEMS_H
#define PROBLEMS_H

#include <stdbool.h>
#include <stddef.h>

/* LeetCode 2, Add Two Numbers. Digits are stored least significant first. */
struct ListNode {
    int val;
    struct ListNode *next;
};

/* Returns a new list that the caller frees, or NULL if memory runs out. */
struct ListNode *add_two_numbers(const struct ListNode *a, const struct ListNode *b);
void free_list(struct ListNode *list);

/* LeetCode 33 and 81, Search in Rotated Sorted Array. Returns an index, or -1. */
int search_rotated(const int *nums, int size, int target);

/* A directed graph stored as adjacency lists. */
struct Graph;

struct Graph *graph_create(size_t nodes);
bool graph_add_edge(struct Graph *graph, size_t from, size_t to);
bool graph_has_path(const struct Graph *graph, size_t from, size_t to);
void graph_free(struct Graph *graph);

#endif
