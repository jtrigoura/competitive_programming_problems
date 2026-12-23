// UVa 821 - Page Hopping
// Floyd-Warshall for all pairs, then average the distances between the pages in use.
#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#define N 101
#define INF 1000000

int d[N][N];
bool used[N];

int main(void) {
    int a, b, tc = 0;
    while (scanf("%d %d", &a, &b) == 2 && (a || b)) {
        for (int i = 1; i < N; i++)
            for (int j = 1; j < N; j++) d[i][j] = INF;
        memset(used, false, sizeof used);
        do {
            d[a][b] = 1;
            used[a] = used[b] = true;
        } while (scanf("%d %d", &a, &b) == 2 && (a || b));
        for (int k = 1; k < N; k++)
            for (int i = 1; i < N; i++)
                for (int j = 1; j < N; j++)
                    if (d[i][k] + d[k][j] < d[i][j]) d[i][j] = d[i][k] + d[k][j];
        int total = 0, n = 0;
        for (int i = 1; i < N; i++) {
            if (!used[i]) continue;
            n++;
            for (int j = 1; j < N; j++)
                if (used[j] && i != j) total += d[i][j];
        }
        printf("Case %d: average length between pages = %.3f clicks\n", ++tc,
               (double)total / (n * (n - 1)));
    }
    return 0;
}
