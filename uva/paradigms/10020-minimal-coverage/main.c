// UVa 10020 - Minimal Coverage
// Greedy interval covering. From the current point, always take the reachable segment that ends
// furthest right.
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int l, r;
} Segment;

int byLeft(const void *a, const void *b) {
    const Segment *p = a, *q = b;
    if (p->l != q->l) return p->l < q->l ? -1 : 1;
    return (p->r > q->r) - (p->r < q->r);
}

int main(void) {
    int tests;
    scanf("%d", &tests);
    while (tests--) {
        int m, l, r, n = 0, capacity = 1024;
        scanf("%d", &m);
        Segment *seg = malloc(capacity * sizeof *seg);
        while (scanf("%d %d", &l, &r) == 2 && (l || r)) {
            if (n == capacity) seg = realloc(seg, (capacity *= 2) * sizeof *seg);
            seg[n++] = (Segment){l, r};
        }
        qsort(seg, n, sizeof *seg, byLeft);
        Segment *chosen = malloc((n + 1) * sizeof *chosen);
        int size = 0, covered = 0, i = 0;
        while (covered < m) {
            Segment best = {0, covered};
            for (; i < n && seg[i].l <= covered; i++)
                if (seg[i].r > best.r) best = seg[i];
            if (best.r == covered) break;
            chosen[size++] = best;
            covered = best.r;
        }
        if (covered < m) size = 0;
        printf("%d\n", size);
        for (int k = 0; k < size; k++) printf("%d %d\n", chosen[k].l, chosen[k].r);
        if (tests) puts("");
        free(seg);
        free(chosen);
    }
    return 0;
}
