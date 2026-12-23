// UVa 562 - Dividing Coins
// Subset sum. Find the reachable total closest to half of the money.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int tests;
    scanf("%d", &tests);
    while (tests--) {
        int m, total = 0;
        scanf("%d", &m);
        bitset<50001> reach;
        reach[0] = 1;
        while (m--) {
            int c;
            scanf("%d", &c);
            total += c;
            reach |= reach << c;
        }
        int half = total / 2;
        while (!reach[half]) half--;
        printf("%d\n", total - 2 * half);
    }
}
