// UVa 558 - Wormholes
// Bellman-Ford from star 0. If an edge still relaxes after n - 1 rounds, there is a negative
// cycle.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int tests;
    scanf("%d", &tests);
    while (tests--) {
        int n, m;
        scanf("%d %d", &n, &m);
        vector<array<int, 3>> edges(m);
        for (auto& e : edges) scanf("%d %d %d", &e[0], &e[1], &e[2]);
        const int INF = 1e9;
        vector<int> dist(n, INF);
        dist[0] = 0;
        bool changed = true;
        for (int round = 0; round < n && changed; round++) {
            changed = false;
            for (auto& e : edges)
                if (dist[e[0]] != INF && dist[e[0]] + e[2] < dist[e[1]]) {
                    dist[e[1]] = dist[e[0]] + e[2];
                    changed = true;
                }
        }
        puts(changed ? "possible" : "not possible");
    }
}
