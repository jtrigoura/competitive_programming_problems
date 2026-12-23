// UVa 100 - The 3n + 1 problem
// Simulate each number in the range and remember the cycle lengths already computed.
#include <stdio.h>

#define MAX 1000000

int memo[MAX];

int cycle(long long n) {
    if (n == 1) return 1;
    if (n < MAX && memo[n]) return memo[n];
    int len = 1 + cycle(n % 2 ? 3 * n + 1 : n / 2);
    if (n < MAX) memo[n] = len;
    return len;
}

int main(void) {
    int i, j;
    while (scanf("%d %d", &i, &j) == 2) {
        int lo = i < j ? i : j, hi = i < j ? j : i, best = 0;
        for (int n = lo; n <= hi; n++) {
            int len = cycle(n);
            if (len > best) best = len;
        }
        printf("%d %d %d\n", i, j, best);
    }
    return 0;
}
