// UVa 820 - Internet Bandwidth
// Maximum flow with Edmonds-Karp. Each link adds capacity in both directions.
#include <limits.h>
#include <stdio.h>
#include <string.h>

#define MAXN 101

int cap[MAXN][MAXN], parent[MAXN], queue[MAXN];

int main(void) {
    int n, tc = 0;
    while (scanf("%d", &n) == 1 && n) {
        int s, t, c;
        scanf("%d %d %d", &s, &t, &c);
        memset(cap, 0, sizeof cap);
        while (c--) {
            int a, b, w;
            scanf("%d %d %d", &a, &b, &w);
            cap[a][b] += w;
            cap[b][a] += w;
        }
        int flow = 0;
        while (1) {
            memset(parent, 0, sizeof parent);
            parent[s] = s;
            int front = 0, back = 0;
            queue[back++] = s;
            while (front < back && !parent[t]) {
                int u = queue[front++];
                for (int v = 1; v <= n; v++)
                    if (!parent[v] && cap[u][v] > 0) {
                        parent[v] = u;
                        queue[back++] = v;
                    }
            }
            if (!parent[t]) break;
            int push = INT_MAX;
            for (int v = t; v != s; v = parent[v])
                if (cap[parent[v]][v] < push) push = cap[parent[v]][v];
            for (int v = t; v != s; v = parent[v]) {
                cap[parent[v]][v] -= push;
                cap[v][parent[v]] += push;
            }
            flow += push;
        }
        printf("Network %d\nThe bandwidth is %d.\n\n", ++tc, flow);
    }
    return 0;
}
