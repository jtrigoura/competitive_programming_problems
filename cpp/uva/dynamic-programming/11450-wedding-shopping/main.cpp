// UVa 11450 - Wedding Shopping
// Track which amounts of money left are reachable after buying each garment.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int tests;
    scanf("%d", &tests);
    while (tests--) {
        int m, c;
        scanf("%d %d", &m, &c);
        vector<bool> left(m + 1, false);
        left[m] = true;
        while (c--) {
            int k, price;
            scanf("%d", &k);
            vector<bool> next(m + 1, false);
            while (k--) {
                scanf("%d", &price);
                for (int v = price; v <= m; v++)
                    if (left[v]) next[v - price] = true;
            }
            left = next;
        }
        int v = 0;
        while (v <= m && !left[v]) v++;
        if (v > m) puts("no solution");
        else printf("%d\n", m - v);
    }
}
