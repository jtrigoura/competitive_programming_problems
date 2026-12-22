// UVa 10003 - Cutting Sticks
// Interval DP. The cost of a piece is its length plus the cheapest way to split it at one of its
// cuts.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int length, n;
    while (scanf("%d", &length) == 1 && length) {
        scanf("%d", &n);
        vector<int> cut(n + 2, 0);
        for (int i = 1; i <= n; i++) scanf("%d", &cut[i]);
        cut[n + 1] = length;
        vector<vector<int>> cost(n + 2, vector<int>(n + 2, 0));
        for (int gap = 2; gap <= n + 1; gap++) {
            for (int l = 0; l + gap <= n + 1; l++) {
                int r = l + gap, best = INT_MAX;
                for (int k = l + 1; k < r; k++) best = min(best, cost[l][k] + cost[k][r]);
                cost[l][r] = best + cut[r] - cut[l];
            }
        }
        printf("The minimum cutting is %d.\n", cost[0][n + 1]);
    }
}
