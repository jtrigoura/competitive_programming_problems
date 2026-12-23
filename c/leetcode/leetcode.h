#ifndef LEETCODE_H
#define LEETCODE_H

#include <stdbool.h>

struct ListNode {
    int val;
    struct ListNode *next;
};

struct TreeNode {
    int val;
    struct TreeNode *left;
    struct TreeNode *right;
};

struct ListNode *removeNthFromEnd(struct ListNode *head, int n);

typedef struct MyQueue MyQueue;
MyQueue *myQueueCreate(void);
void myQueuePush(MyQueue *queue, int x);
int myQueuePop(MyQueue *queue);
int myQueuePeek(MyQueue *queue);
bool myQueueEmpty(const MyQueue *queue);
void myQueueFree(MyQueue *queue);

struct TreeNode *lowestCommonAncestor(struct TreeNode *root, struct TreeNode *p, struct TreeNode *q);
bool isSubtree(const struct TreeNode *root, const struct TreeNode *subRoot);
void floodFill(int **image, int rows, int cols, int sr, int sc, int color);
int daysBetweenDates(const char *a, const char *b);
long long minEnd(int n, int x);

#endif
