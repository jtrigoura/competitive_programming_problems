// UVa 11235 - Frequent Values
// The array is sorted, so equal values form runs. Handle the two partial runs directly and use a
// sparse table over the full runs between them.
#include <stdio.h>

#define MAXN 100001
#define LOG 17

int run[MAXN], start[MAXN], best[LOG][MAXN];

int max(int a, int b) { return a > b ? a : b; }

int main(void) {
    int n, q;
    while (scanf("%d", &n) == 1 && n) {
        scanf("%d", &q);
        int runs = 0, prev = 0;
        for (int i = 0; i < n; i++) {
            int x;
            scanf("%d", &x);
            if (i == 0 || x != prev) {
                start[runs] = i;
                best[0][runs++] = 0;
            }
            best[0][runs - 1]++;
            run[i] = runs - 1;
            prev = x;
        }
        for (int k = 1; (1 << k) <= runs; k++)
            for (int i = 0; i + (1 << k) <= runs; i++)
                best[k][i] = max(best[k - 1][i], best[k - 1][i + (1 << (k - 1))]);
        while (q--) {
            int a, b;
            scanf("%d %d", &a, &b);
            a--;
            b--;
            int ra = run[a], rb = run[b], ans;
            if (ra == rb) {
                ans = b - a + 1;
            } else {
                ans = max(start[ra + 1] - a, b - start[rb] + 1);
                int l = ra + 1, r = rb - 1;
                if (l <= r) {
                    int k = 0;
                    while ((2 << k) <= r - l + 1) k++;
                    ans = max(ans, max(best[k][l], best[k][r - (1 << k) + 1]));
                }
            }
            printf("%d\n", ans);
        }
    }
    return 0;
}
