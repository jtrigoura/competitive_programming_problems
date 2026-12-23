// UVa 10496 - Collecting Beepers
// Travelling salesman with a bitmask DP over the visited beepers and Manhattan distances.
#include <stdio.h>
#include <stdlib.h>

#define MAXN 10
#define INF 1000000000

int x[MAXN + 1], y[MAXN + 1], dp[1 << MAXN][MAXN];

int min(int a, int b) { return a < b ? a : b; }

int dist(int i, int j) { return abs(x[i] - x[j]) + abs(y[i] - y[j]); }

int main(void) {
    int tests;
    scanf("%d", &tests);
    while (tests--) {
        int w, h, sx, sy, n;
        scanf("%d %d %d %d %d", &w, &h, &sx, &sy, &n);
        for (int i = 0; i < n; i++) scanf("%d %d", &x[i], &y[i]);
        x[n] = sx;  // the start goes after the beepers
        y[n] = sy;
        for (int mask = 0; mask < (1 << n); mask++)
            for (int i = 0; i < n; i++) dp[mask][i] = INF;
        for (int i = 0; i < n; i++) dp[1 << i][i] = dist(i, n);
        for (int mask = 1; mask < (1 << n); mask++)
            for (int i = 0; i < n; i++) {
                if (dp[mask][i] == INF) continue;
                for (int j = 0; j < n; j++) {
                    if (mask >> j & 1) continue;
                    int *next = &dp[mask | 1 << j][j];
                    *next = min(*next, dp[mask][i] + dist(i, j));
                }
            }
        int best = n ? INF : 0;
        for (int i = 0; i < n; i++) best = min(best, dp[(1 << n) - 1][i] + dist(i, n));
        printf("The shortest path has length %d\n", best);
    }
    return 0;
}
