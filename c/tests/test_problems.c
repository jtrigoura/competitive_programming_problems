#include "../problems.h"

#include <stdio.h>

static int failures = 0;

#define CHECK(condition)                                                   \
    do {                                                                   \
        if (!(condition)) {                                                \
            printf("FAILED line %d: %s\n", __LINE__, #condition);          \
            failures++;                                                    \
        }                                                                  \
    } while (0)

static void test_add_two_numbers(void) {
    struct ListNode a[3] = {{9, &a[1]}, {9, &a[2]}, {9, NULL}};
    struct ListNode b[1] = {{1, NULL}};
    struct ListNode *sum = add_two_numbers(a, b); /* 999 + 1 = 1000 */
    int value = 0, scale = 1;
    for (struct ListNode *n = sum; n != NULL; n = n->next, scale *= 10) {
        value += n->val * scale;
    }
    CHECK(value == 1000);
    free_list(sum);
}

static void test_search_rotated(void) {
    int nums[] = {5, 6, 0, 1, 2, 3, 4};
    for (int i = 0; i < 7; i++) {
        CHECK(search_rotated(nums, 7, nums[i]) == i);
    }
    CHECK(search_rotated(nums, 7, 9) == -1);
    CHECK(search_rotated(nums, 0, 9) == -1);
    int duplicates[] = {1, 0, 1, 1, 1};
    CHECK(search_rotated(duplicates, 5, 0) == 1);
}

static void test_graph(void) {
    struct Graph *g = graph_create(5);
    CHECK(g != NULL);
    CHECK(graph_add_edge(g, 0, 1));
    CHECK(graph_add_edge(g, 1, 2));
    CHECK(graph_add_edge(g, 2, 0));
    CHECK(graph_add_edge(g, 3, 4));
    CHECK(!graph_add_edge(g, 0, 5));
    CHECK(graph_has_path(g, 0, 2));
    CHECK(!graph_has_path(g, 0, 4));
    CHECK(!graph_has_path(g, 4, 3));
    graph_free(g);
}

int main(void) {
    test_add_two_numbers();
    test_search_rotated();
    test_graph();
    puts(failures == 0 ? "All tests passed" : "Some tests failed");
    return failures == 0 ? 0 : 1;
}
