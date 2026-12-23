// UVa 10080 - Gopher II
// Bipartite matching between gophers and the holes they can reach in time, with augmenting paths.
#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#define MAXN 101

int n, m, owner[MAXN];
bool reach[MAXN][MAXN], tried[MAXN];

bool augment(int g) {
    for (int h = 0; h < m; h++) {
        if (!reach[g][h] || tried[h]) continue;
        tried[h] = true;
        if (owner[h] < 0 || augment(owner[h])) {
            owner[h] = g;
            return true;
        }
    }
    return false;
}

int main(void) {
    int s, v;
    while (scanf("%d %d %d %d", &n, &m, &s, &v) == 4) {
        double gx[MAXN], gy[MAXN], hx[MAXN], hy[MAXN];
        for (int i = 0; i < n; i++) scanf("%lf %lf", &gx[i], &gy[i]);
        for (int j = 0; j < m; j++) scanf("%lf %lf", &hx[j], &hy[j]);
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++) {
                double dx = gx[i] - hx[j], dy = gy[i] - hy[j];
                reach[i][j] = sqrt(dx * dx + dy * dy) <= s * v + 1e-9;
            }
        for (int j = 0; j < m; j++) owner[j] = -1;
        int saved = 0;
        for (int i = 0; i < n; i++) {
            memset(tried, false, sizeof tried);
            saved += augment(i);
        }
        printf("%d\n", n - saved);
    }
    return 0;
}
