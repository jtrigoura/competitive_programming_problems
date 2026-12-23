// UVa 12532 - Interval Product
// Only the sign matters, so keep a segment tree of -1, 0 and 1 with products in the inner nodes.
#include <stdio.h>
#include <stdlib.h>

int sign(int x) { return (x > 0) - (x < 0); }

int main(void) {
    int n, k;
    while (scanf("%d %d", &n, &k) == 2) {
        int *t = malloc((2 * n + 1) * sizeof *t);
        char *out = malloc(k + 1);
        int len = 0;
        for (int i = 0; i < n; i++) {
            int x;
            scanf("%d", &x);
            t[n + i] = sign(x);
        }
        for (int i = n - 1; i > 0; i--) t[i] = t[2 * i] * t[2 * i + 1];
        while (k--) {
            char c;
            int a, b;
            scanf(" %c %d %d", &c, &a, &b);
            if (c == 'C') {
                int p = a - 1 + n;
                t[p] = sign(b);
                for (p /= 2; p >= 1; p /= 2) t[p] = t[2 * p] * t[2 * p + 1];
            } else {
                int res = 1;
                for (int l = a - 1 + n, r = b + n; l < r; l /= 2, r /= 2) {
                    if (l & 1) res *= t[l++];
                    if (r & 1) res *= t[--r];
                }
                out[len++] = res > 0 ? '+' : res < 0 ? '-' : '0';
            }
        }
        out[len] = '\0';
        puts(out);
        free(t);
        free(out);
    }
    return 0;
}
