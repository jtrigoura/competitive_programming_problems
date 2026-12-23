// UVa 410 - Station Balance
// Greedy. Pad with empty specimens up to 2C, sort by mass, then pair the lightest with the
// heaviest.
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#define MAXC 5

typedef struct {
    int first, second;
} Pair;

int compare(const void *a, const void *b) {
    const Pair *p = a, *q = b;
    return p->first != q->first ? p->first - q->first : p->second - q->second;
}

int main(void) {
    int c, s, tc = 0;
    while (scanf("%d %d", &c, &s) == 2) {
        Pair a[2 * MAXC], chambers[MAXC];  // a holds (mass, position in the input)
        int mass[2 * MAXC] = {0};
        double total = 0;
        for (int i = 0; i < 2 * c; i++) {
            if (i < s) scanf("%d", &mass[i]);
            a[i] = (Pair){mass[i], i};
            total += mass[i];
        }
        qsort(a, 2 * c, sizeof *a, compare);
        for (int i = 0; i < c; i++) {
            int x = a[i].second, y = a[2 * c - 1 - i].second;
            chambers[i] = x < y ? (Pair){x, y} : (Pair){y, x};
        }
        qsort(chambers, c, sizeof *chambers, compare);

        printf("Set #%d\n", ++tc);
        double avg = total / c, imbalance = 0;
        for (int i = 0; i < c; i++) {
            int x = chambers[i].first, y = chambers[i].second;
            printf(" %d:", i);
            if (x < s) printf(" %d", mass[x]);
            if (y < s) printf(" %d", mass[y]);
            puts("");
            imbalance += fabs(mass[x] + mass[y] - avg);
        }
        printf("IMBALANCE = %.5f\n\n", imbalance);
    }
    return 0;
}
