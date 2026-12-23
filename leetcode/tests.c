#include <stdio.h>
#include <stdlib.h>

#include "leetcode.h"

static int failures = 0;

#define CHECK(condition)                                           \
    do {                                                           \
        if (!(condition)) {                                        \
            printf("FAILED line %d: %s\n", __LINE__, #condition);  \
            failures++;                                            \
        }                                                          \
    } while (0)

// Builds the list 1..size, removes a node, and compares what is left with the expected values.
static bool removeNthGives(int size, int n, const int *expected) {
    struct ListNode *head = NULL;
    for (int val = size; val >= 1; val--) {
        struct ListNode *node = malloc(sizeof *node);
        *node = (struct ListNode){val, head};
        head = node;
    }
    head = removeNthFromEnd(head, n);
    int length = 0;
    bool same = true;
    while (head) {
        struct ListNode *next = head->next;
        same = same && length < size - 1 && head->val == expected[length];
        length++;
        free(head);
        head = next;
    }
    return same && length == size - 1;
}

static long long minEndBruteForce(int n, int x) {
    long long value = x;
    while (--n > 0) {
        do value++;
        while ((value & x) != x);
    }
    return value;
}

int main(void) {
    CHECK(removeNthGives(5, 2, (int[]){1, 2, 3, 5}));
    CHECK(removeNthGives(2, 2, (int[]){2}));
    CHECK(removeNthGives(1, 1, NULL));

    MyQueue *queue = myQueueCreate();
    myQueuePush(queue, 1);
    myQueuePush(queue, 2);
    CHECK(myQueuePeek(queue) == 1);
    CHECK(myQueuePop(queue) == 1);
    myQueuePush(queue, 3);
    CHECK(myQueuePop(queue) == 2);
    CHECK(myQueuePop(queue) == 3);
    CHECK(myQueueEmpty(queue));
    myQueueFree(queue);

    struct TreeNode four = {4, NULL, NULL}, five = {5, NULL, NULL}, three = {3, NULL, NULL};
    struct TreeNode two = {2, &four, &five}, one = {1, &two, &three};
    CHECK(lowestCommonAncestor(&one, &four, &five) == &two);
    CHECK(lowestCommonAncestor(&one, &four, &three) == &one);
    CHECK(lowestCommonAncestor(&one, &two, &four) == &two);

    struct TreeNode same = {2, &four, &five}, partial = {2, &four, NULL};
    CHECK(isSubtree(&one, &same));
    CHECK(!isSubtree(&one, &partial));

    int row0[] = {1, 1, 1}, row1[] = {1, 1, 0}, row2[] = {1, 0, 1};
    int *image[] = {row0, row1, row2};
    const int filled[3][3] = {{2, 2, 2}, {2, 2, 0}, {2, 0, 1}};
    floodFill(image, 3, 3, 1, 1, 2);
    for (int r = 0; r < 3; r++)
        for (int c = 0; c < 3; c++) CHECK(image[r][c] == filled[r][c]);
    int zeros[] = {0, 0};
    int *blank[] = {zeros};
    floodFill(blank, 1, 2, 0, 0, 0);
    CHECK(zeros[0] == 0 && zeros[1] == 0);

    CHECK(daysBetweenDates("2019-06-29", "2019-06-30") == 1);
    CHECK(daysBetweenDates("2020-01-15", "2019-12-31") == 15);
    CHECK(daysBetweenDates("2100-02-28", "2100-03-01") == 1);
    CHECK(daysBetweenDates("2000-02-28", "2000-03-01") == 2);

    for (int x = 1; x <= 40; x++)
        for (int n = 1; n <= 40; n++) CHECK(minEnd(n, x) == minEndBruteForce(n, x));

    puts(failures == 0 ? "All tests passed" : "Some tests failed");
    return failures != 0;
}
