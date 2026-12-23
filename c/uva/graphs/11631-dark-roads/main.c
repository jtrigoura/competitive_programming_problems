// UVa 11631 - Dark Roads
// The savings are the total road length minus the minimum spanning tree, found with Kruskal.
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int x, y, length;
} Road;

int *parent;

int find(int x) {
    while (parent[x] != x) x = parent[x] = parent[parent[x]];
    return x;
}

int byLength(const void *a, const void *b) {
    int x = ((const Road *)a)->length, y = ((const Road *)b)->length;
    return (x > y) - (x < y);
}

int main(void) {
    int m, n;
    while (scanf("%d %d", &m, &n) == 2 && (m || n)) {
        Road *roads = malloc((n + 1) * sizeof *roads);
        for (int i = 0; i < n; i++) scanf("%d %d %d", &roads[i].x, &roads[i].y, &roads[i].length);
        qsort(roads, n, sizeof *roads, byLength);
        parent = malloc((m + 1) * sizeof *parent);
        for (int i = 0; i < m; i++) parent[i] = i;
        long long saved = 0;
        for (int i = 0; i < n; i++) {
            int x = find(roads[i].x), y = find(roads[i].y);
            if (x == y) saved += roads[i].length;
            else parent[x] = y;
        }
        printf("%lld\n", saved);
        free(roads);
        free(parent);
    }
    return 0;
}
