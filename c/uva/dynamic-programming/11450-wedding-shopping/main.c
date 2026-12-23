// UVa 11450 - Wedding Shopping
// Track which amounts of money left are reachable after buying each garment.
#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#define MAXM 201

int main(void) {
    int tests;
    scanf("%d", &tests);
    while (tests--) {
        int m, c;
        scanf("%d %d", &m, &c);
        bool left[MAXM] = {false};
        left[m] = true;
        while (c--) {
            int k, price;
            scanf("%d", &k);
            bool next[MAXM] = {false};
            while (k--) {
                scanf("%d", &price);
                for (int v = price; v <= m; v++)
                    if (left[v]) next[v - price] = true;
            }
            memcpy(left, next, sizeof left);
        }
        int v = 0;
        while (v <= m && !left[v]) v++;
        if (v > m) puts("no solution");
        else printf("%d\n", m - v);
    }
    return 0;
}
