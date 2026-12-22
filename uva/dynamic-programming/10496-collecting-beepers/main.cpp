// UVa 10496 - Collecting Beepers
// Travelling salesman with a bitmask DP over the visited beepers and Manhattan distances.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int tests;
    scanf("%d", &tests);
    while (tests--) {
        int w, h, sx, sy, n;
        scanf("%d %d %d %d %d", &w, &h, &sx, &sy, &n);
        vector<int> x(n), y(n);
        for (int i = 0; i < n; i++) scanf("%d %d", &x[i], &y[i]);
        const int INF = 1e9;
        vector<vector<int>> dp(1 << n, vector<int>(n, INF));
        auto home = [&](int i) { return abs(x[i] - sx) + abs(y[i] - sy); };
        for (int i = 0; i < n; i++) dp[1 << i][i] = home(i);
        for (int mask = 1; mask < (1 << n); mask++)
            for (int i = 0; i < n; i++) {
                if (dp[mask][i] == INF) continue;
                for (int j = 0; j < n; j++) {
                    if (mask >> j & 1) continue;
                    int& next = dp[mask | 1 << j][j];
                    next = min(next, dp[mask][i] + abs(x[i] - x[j]) + abs(y[i] - y[j]));
                }
            }
        int best = n ? INF : 0;
        for (int i = 0; i < n; i++) best = min(best, dp[(1 << n) - 1][i] + home(i));
        printf("The shortest path has length %d\n", best);
    }
}
