// UVa 11995 - I Can Guess the Data Structure!
// Run all three structures side by side and drop each one as soon as it returns the wrong
// element.
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int n;
    while (scanf("%d", &n) == 1) {
        int *stack = malloc((n + 1) * sizeof *stack);
        int *queue = malloc((n + 1) * sizeof *queue);
        int *sorted = malloc((n + 1) * sizeof *sorted);  // priority queue, largest value last
        int size = 0, front = 0;
        bool isStack = true, isQueue = true, isPq = true;
        while (n--) {
            int type, x;
            scanf("%d %d", &type, &x);
            if (type == 1) {
                stack[size] = x;
                queue[front + size] = x;
                int i = size++;
                for (; i > 0 && sorted[i - 1] > x; i--) sorted[i] = sorted[i - 1];
                sorted[i] = x;
            } else if (size == 0) {
                isStack = isQueue = isPq = false;
            } else {
                size--;
                isStack = isStack && stack[size] == x;
                isQueue = isQueue && queue[front++] == x;
                isPq = isPq && sorted[size] == x;
                if (!isQueue) front = 0;  // the queue no longer matters, so keep it in bounds
            }
        }
        int options = isStack + isQueue + isPq;
        if (options == 0) puts("impossible");
        else if (options > 1) puts("not sure");
        else puts(isStack ? "stack" : isQueue ? "queue" : "priority queue");
        free(stack);
        free(queue);
        free(sorted);
    }
    return 0;
}
