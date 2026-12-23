#include <stdlib.h>

#include "leetcode.h"

#define MAX_CALLS 100  // the problem makes at most 100 calls

// Each value moves between the stacks once, so every operation is O(1) amortized.
struct MyQueue {
    int in[MAX_CALLS], out[MAX_CALLS];
    int inSize, outSize;
};

MyQueue *myQueueCreate(void) { return calloc(1, sizeof(MyQueue)); }

void myQueuePush(MyQueue *queue, int x) { queue->in[queue->inSize++] = x; }

int myQueuePeek(MyQueue *queue) {
    if (queue->outSize == 0)
        while (queue->inSize > 0) queue->out[queue->outSize++] = queue->in[--queue->inSize];
    return queue->out[queue->outSize - 1];
}

int myQueuePop(MyQueue *queue) {
    int front = myQueuePeek(queue);
    queue->outSize--;
    return front;
}

bool myQueueEmpty(const MyQueue *queue) { return queue->inSize == 0 && queue->outSize == 0; }

void myQueueFree(MyQueue *queue) { free(queue); }
