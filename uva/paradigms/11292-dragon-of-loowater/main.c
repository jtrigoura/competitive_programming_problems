// UVa 11292 - The Dragon of Loowater
// Greedy. Sort both lists and give each head the shortest knight who can still cut it.
#include <stdio.h>
#include <stdlib.h>

int ascending(const void *a, const void *b) {
    int x = *(const int *)a, y = *(const int *)b;
    return (x > y) - (x < y);
}

int main(void) {
    int n, m;
    while (scanf("%d %d", &n, &m) == 2 && (n || m)) {
        int *head = malloc((n + 1) * sizeof *head), *knight = malloc((m + 1) * sizeof *knight);
        for (int i = 0; i < n; i++) scanf("%d", &head[i]);
        for (int i = 0; i < m; i++) scanf("%d", &knight[i]);
        qsort(head, n, sizeof *head, ascending);
        qsort(knight, m, sizeof *knight, ascending);
        long long cost = 0;
        int done = 0;
        for (int i = 0; i < m && done < n; i++) {
            if (knight[i] >= head[done]) {
                cost += knight[i];
                done++;
            }
        }
        if (done == n) printf("%lld\n", cost);
        else puts("Loowater is doomed!");
        free(head);
        free(knight);
    }
    return 0;
}
