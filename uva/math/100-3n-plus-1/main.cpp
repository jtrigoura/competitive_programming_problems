// UVa 100 - The 3n + 1 problem
// Simulate each number in the range and remember the cycle lengths already computed.
#include <bits/stdc++.h>
using namespace std;

const int MAX = 1000000;
int memo[MAX];

int cycle(long long n) {
    if (n == 1) return 1;
    if (n < MAX && memo[n]) return memo[n];
    int len = 1 + cycle(n % 2 ? 3 * n + 1 : n / 2);
    if (n < MAX) memo[n] = len;
    return len;
}

int main() {
    int i, j;
    while (scanf("%d %d", &i, &j) == 2) {
        int best = 0;
        for (int n = min(i, j); n <= max(i, j); n++) best = max(best, cycle(n));
        printf("%d %d %d\n", i, j, best);
    }
}
