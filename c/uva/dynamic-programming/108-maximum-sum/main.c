// UVa 108 - Maximum Sum
// Fix a pair of rows, squash the rows between them into column sums, and run Kadane. O(n^3).
#include <limits.h>
#include <stdio.h>
#include <string.h>

#define MAXN 100

int a[MAXN][MAXN], col[MAXN];

int main(void) {
    int n;
    while (scanf("%d", &n) == 1) {
        for (int r = 0; r < n; r++)
            for (int c = 0; c < n; c++) scanf("%d", &a[r][c]);
        int best = INT_MIN;
        for (int top = 0; top < n; top++) {
            memset(col, 0, sizeof col);
            for (int bottom = top; bottom < n; bottom++) {
                int run = 0;
                for (int c = 0; c < n; c++) {
                    col[c] += a[bottom][c];
                    run = (run > 0 ? run : 0) + col[c];
                    if (run > best) best = run;
                }
            }
        }
        printf("%d\n", best);
    }
    return 0;
}
