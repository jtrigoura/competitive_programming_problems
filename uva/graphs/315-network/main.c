// UVa 315 - Network
// Count articulation points with Tarjan's low-link values.
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAXN 101

int n, timer, num[MAXN], low[MAXN];
bool adj[MAXN][MAXN], critical[MAXN];

int min(int a, int b) { return a < b ? a : b; }

void dfs(int u, int parent) {
    num[u] = low[u] = ++timer;
    int children = 0;
    for (int v = 1; v <= n; v++) {
        if (!adj[u][v]) continue;
        if (!num[v]) {
            children++;
            dfs(v, u);
            low[u] = min(low[u], low[v]);
            if (parent && low[v] >= num[u]) critical[u] = true;
        } else if (v != parent) {
            low[u] = min(low[u], num[v]);
        }
    }
    if (!parent && children > 1) critical[u] = true;
}

int main(void) {
    char line[4096];
    while (fgets(line, sizeof line, stdin) && (n = atoi(line)) != 0) {
        memset(adj, false, sizeof adj);
        memset(num, 0, sizeof num);
        memset(critical, false, sizeof critical);
        timer = 0;
        while (fgets(line, sizeof line, stdin)) {
            char *rest = line, *end;
            int u = strtol(rest, &end, 10);
            if (u == 0) break;
            for (rest = end;; rest = end) {
                int v = strtol(rest, &end, 10);
                if (end == rest) break;
                adj[u][v] = adj[v][u] = true;
            }
        }
        int count = 0;
        for (int u = 1; u <= n; u++)
            if (!num[u]) dfs(u, 0);
        for (int u = 1; u <= n; u++) count += critical[u];
        printf("%d\n", count);
    }
    return 0;
}
