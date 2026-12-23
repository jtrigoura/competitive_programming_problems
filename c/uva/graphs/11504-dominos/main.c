// UVa 11504 - Dominos
// Order the tiles by DFS finish time, then knock them over from the last finished to the first.
// Every new start is a source component.
#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#define MAXN 100001

int n, m;
int head[MAXN], to[MAXN], nextEdge[MAXN];  // edges as linked lists, 0 ends a list
int current[MAXN], stack[MAXN], order[MAXN];
bool seen[MAXN];

int main(void) {
    int tests;
    scanf("%d", &tests);
    while (tests--) {
        scanf("%d %d", &n, &m);
        memset(head, 0, sizeof head);
        for (int e = 1; e <= m; e++) {
            int x;
            scanf("%d %d", &x, &to[e]);
            nextEdge[e] = head[x];
            head[x] = e;
        }
        memcpy(current, head, sizeof head);
        memset(seen, false, sizeof seen);
        int finished = 0;
        for (int s = 1; s <= n; s++) {
            if (seen[s]) continue;
            int size = 0;
            stack[size++] = s;
            seen[s] = true;
            while (size) {
                int u = stack[size - 1], e = current[u];
                if (!e) {
                    order[finished++] = u;
                    size--;
                    continue;
                }
                current[u] = nextEdge[e];
                if (!seen[to[e]]) {
                    seen[to[e]] = true;
                    stack[size++] = to[e];
                }
            }
        }
        memset(seen, false, sizeof seen);
        int pushes = 0;
        for (int i = n - 1; i >= 0; i--) {
            if (seen[order[i]]) continue;
            pushes++;
            int size = 0;
            stack[size++] = order[i];
            seen[order[i]] = true;
            while (size) {
                int u = stack[--size];
                for (int e = head[u]; e; e = nextEdge[e])
                    if (!seen[to[e]]) {
                        seen[to[e]] = true;
                        stack[size++] = to[e];
                    }
            }
        }
        printf("%d\n", pushes);
    }
    return 0;
}
