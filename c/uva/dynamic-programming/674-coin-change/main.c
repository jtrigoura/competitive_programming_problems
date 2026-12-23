// UVa 674 - Coin Change
// Count the ways with an unbounded knapsack, one coin type at a time.
#include <stdio.h>

#define MAX 7489

int ways[MAX + 1];

int main(void) {
    const int coins[] = {1, 5, 10, 25, 50};
    ways[0] = 1;
    for (int i = 0; i < 5; i++)
        for (int v = coins[i]; v <= MAX; v++) ways[v] += ways[v - coins[i]];
    int n;
    while (scanf("%d", &n) == 1) printf("%d\n", ways[n]);
    return 0;
}
