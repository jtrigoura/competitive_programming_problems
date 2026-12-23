// UVa 796 - Critical Links
// Find bridges with Tarjan's low-link values, then print them in sorted order.
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int a, b;
} Link;

int **adj, *degree, *num, *low;
Link *bridges;
int count, timer;

int min(int a, int b) { return a < b ? a : b; }
int max(int a, int b) { return a > b ? a : b; }

int compare(const void *x, const void *y) {
    const Link *p = x, *q = y;
    return p->a != q->a ? p->a - q->a : p->b - q->b;
}

void dfs(int u, int parent) {
    num[u] = low[u] = ++timer;
    for (int i = 0; i < degree[u]; i++) {
        int v = adj[u][i];
        if (!num[v]) {
            dfs(v, u);
            low[u] = min(low[u], low[v]);
            if (low[v] > num[u]) bridges[count++] = (Link){min(u, v), max(u, v)};
        } else if (v != parent) {
            low[u] = min(low[u], num[v]);
        }
    }
}

int main(void) {
    int n;
    while (scanf("%d", &n) == 1) {
        adj = calloc(n + 1, sizeof *adj);
        degree = calloc(n + 1, sizeof *degree);
        num = calloc(n + 1, sizeof *num);
        low = calloc(n + 1, sizeof *low);
        bridges = malloc((n + 1) * sizeof *bridges);
        count = timer = 0;
        for (int i = 0; i < n; i++) {
            int u, k;
            scanf("%d (%d)", &u, &k);
            adj[u] = malloc((k + 1) * sizeof **adj);
            degree[u] = k;
            for (int j = 0; j < k; j++) scanf("%d", &adj[u][j]);
        }
        for (int u = 0; u < n; u++)
            if (!num[u]) dfs(u, -1);
        qsort(bridges, count, sizeof *bridges, compare);
        printf("%d critical links\n", count);
        for (int i = 0; i < count; i++) printf("%d - %d\n", bridges[i].a, bridges[i].b);
        puts("");
        for (int u = 0; u < n; u++) free(adj[u]);
        free(adj);
        free(degree);
        free(num);
        free(low);
        free(bridges);
    }
    return 0;
}
