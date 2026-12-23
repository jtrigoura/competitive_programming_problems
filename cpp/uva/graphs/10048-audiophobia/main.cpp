// UVa 10048 - Audiophobia
// Minimax paths with a Floyd-Warshall that keeps the smallest possible loudest street.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int c, s, q, tc = 0;
    while (scanf("%d %d %d", &c, &s, &q) == 3 && (c || s || q)) {
        const int INF = INT_MAX;
        vector<vector<int>> d(c + 1, vector<int>(c + 1, INF));
        while (s--) {
            int a, b, w;
            scanf("%d %d %d", &a, &b, &w);
            d[a][b] = d[b][a] = min(d[a][b], w);
        }
        for (int k = 1; k <= c; k++)
            for (int i = 1; i <= c; i++)
                for (int j = 1; j <= c; j++) d[i][j] = min(d[i][j], max(d[i][k], d[k][j]));
        if (tc) puts("");
        printf("Case #%d\n", ++tc);
        while (q--) {
            int a, b;
            scanf("%d %d", &a, &b);
            if (d[a][b] == INF) puts("no path");
            else printf("%d\n", d[a][b]);
        }
    }
}
