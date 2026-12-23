// UVa 558 - Wormholes
// Bellman-Ford from star 0. If an edge still relaxes after n - 1 rounds, there is a negative
// cycle.
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#define INF 1000000000

typedef struct {
    int from, to, years;
} Edge;

int main(void) {
    int tests;
    scanf("%d", &tests);
    while (tests--) {
        int n, m;
        scanf("%d %d", &n, &m);
        Edge *edges = malloc((m + 1) * sizeof *edges);
        int *dist = malloc((n + 1) * sizeof *dist);
        for (int i = 0; i < m; i++) scanf("%d %d %d", &edges[i].from, &edges[i].to, &edges[i].years);
        for (int i = 0; i < n; i++) dist[i] = INF;
        dist[0] = 0;
        bool changed = true;
        for (int round = 0; round < n && changed; round++) {
            changed = false;
            for (int i = 0; i < m; i++) {
                Edge e = edges[i];
                if (dist[e.from] != INF && dist[e.from] + e.years < dist[e.to]) {
                    dist[e.to] = dist[e.from] + e.years;
                    changed = true;
                }
            }
        }
        puts(changed ? "possible" : "not possible");
        free(edges);
        free(dist);
    }
    return 0;
}
