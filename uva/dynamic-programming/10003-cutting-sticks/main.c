// UVa 10003 - Cutting Sticks
// Interval DP. The cost of a piece is its length plus the cheapest way to split it at one of its
// cuts.
#include <limits.h>
#include <stdio.h>

int cut[52], cost[52][52];  // fewer than 50 cuts, plus both ends

int main(void) {
    int length, n;
    while (scanf("%d", &length) == 1 && length) {
        scanf("%d", &n);
        for (int i = 1; i <= n; i++) scanf("%d", &cut[i]);
        cut[n + 1] = length;
        for (int l = 0; l <= n; l++) cost[l][l + 1] = 0;
        for (int gap = 2; gap <= n + 1; gap++) {
            for (int l = 0; l + gap <= n + 1; l++) {
                int r = l + gap, best = INT_MAX;
                for (int k = l + 1; k < r; k++)
                    if (cost[l][k] + cost[k][r] < best) best = cost[l][k] + cost[k][r];
                cost[l][r] = best + cut[r] - cut[l];
            }
        }
        printf("The minimum cutting is %d.\n", cost[0][n + 1]);
    }
    return 0;
}
