// UVa 674 - Coin Change
// Count the ways with an unbounded knapsack, one coin type at a time.
#include <bits/stdc++.h>
using namespace std;

int main() {
    const int MAX = 7489;
    vector<int> ways(MAX + 1, 0);
    ways[0] = 1;
    for (int coin : {1, 5, 10, 25, 50})
        for (int v = coin; v <= MAX; v++) ways[v] += ways[v - coin];
    int n;
    while (scanf("%d", &n) == 1) printf("%d\n", ways[n]);
}
