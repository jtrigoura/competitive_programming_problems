// UVa 10038 - Jolly Jumpers
// Mark every absolute difference in a boolean table, then check that 1..n-1 all appear.
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int n;
    while (scanf("%d", &n) == 1) {
        bool *seen = calloc(n + 1, sizeof *seen);
        int prev, cur;
        scanf("%d", &prev);
        for (int i = 1; i < n; i++) {
            scanf("%d", &cur);
            long long d = llabs((long long)cur - prev);
            if (d < n) seen[d] = true;
            prev = cur;
        }
        bool jolly = true;
        for (int d = 1; d < n; d++) jolly = jolly && seen[d];
        puts(jolly ? "Jolly" : "Not jolly");
        free(seen);
    }
    return 0;
}
