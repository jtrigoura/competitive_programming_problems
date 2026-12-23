// UVa 10305 - Ordering Tasks
// Topological sort with Kahn's algorithm. Any valid order is accepted.
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int n, m;
    while (scanf("%d %d", &n, &m) == 2 && (n || m)) {
        int *from = malloc((m + 1) * sizeof *from), *to = malloc((m + 1) * sizeof *to);
        int *indeg = calloc(n + 1, sizeof *indeg), *order = malloc((n + 1) * sizeof *order);
        for (int e = 0; e < m; e++) {
            scanf("%d %d", &from[e], &to[e]);
            indeg[to[e]]++;
        }
        int size = 0;
        for (int u = 1; u <= n; u++)
            if (!indeg[u]) order[size++] = u;
        // There are at most 100 tasks, so scanning every edge for each one is fast enough.
        for (int i = 0; i < size; i++)
            for (int e = 0; e < m; e++)
                if (from[e] == order[i] && --indeg[to[e]] == 0) order[size++] = to[e];
        for (int i = 0; i < size; i++) printf(i ? " %d" : "%d", order[i]);
        puts("");
        free(from);
        free(to);
        free(indeg);
        free(order);
    }
    return 0;
}
