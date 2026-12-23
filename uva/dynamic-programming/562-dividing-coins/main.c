// UVa 562 - Dividing Coins
// Subset sum. Find the reachable total closest to half of the money.
#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#define MAXSUM 50001  // at most 100 coins of up to 500 cents

bool reach[MAXSUM];

int main(void) {
    int tests;
    scanf("%d", &tests);
    while (tests--) {
        int m, total = 0;
        scanf("%d", &m);
        memset(reach, false, sizeof reach);
        reach[0] = true;
        while (m--) {
            int c;
            scanf("%d", &c);
            total += c;
            for (int v = total; v >= c; v--) reach[v] = reach[v] || reach[v - c];
        }
        int half = total / 2;
        while (!reach[half]) half--;
        printf("%d\n", total - 2 * half);
    }
    return 0;
}
