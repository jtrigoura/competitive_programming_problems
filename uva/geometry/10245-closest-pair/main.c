// UVa 10245 - The Closest Pair Problem
// Divide and conquer on x, merging by y so the strip check stays linear. O(n log n).
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAXN 10001

typedef struct {
    double x, y;
} Point;

Point p[MAXN], buffer[MAXN];

int byX(const void *a, const void *b) {
    const Point *u = a, *v = b;
    if (u->x != v->x) return u->x < v->x ? -1 : 1;
    return (u->y > v->y) - (u->y < v->y);
}

// Returns the smallest distance in [l, r) and leaves that range sorted by y.
double closest(int l, int r) {
    if (r - l < 2) return 1e18;
    int m = (l + r) / 2;
    double midX = p[m].x;
    double best = fmin(closest(l, m), closest(m, r));
    for (int i = l, j = m, k = 0; k < r - l; k++)
        buffer[k] = j == r || (i < m && p[i].y <= p[j].y) ? p[i++] : p[j++];
    memcpy(p + l, buffer, (r - l) * sizeof *p);

    Point *strip = buffer;  // the merge is done, so the buffer is free again
    int size = 0;
    for (int i = l; i < r; i++) {
        if (fabs(p[i].x - midX) >= best) continue;
        for (int j = size - 1; j >= 0 && p[i].y - strip[j].y < best; j--)
            best = fmin(best, hypot(p[i].x - strip[j].x, p[i].y - strip[j].y));
        strip[size++] = p[i];
    }
    return best;
}

int main(void) {
    int n;
    while (scanf("%d", &n) == 1 && n) {
        for (int i = 0; i < n; i++) scanf("%lf %lf", &p[i].x, &p[i].y);
        qsort(p, n, sizeof *p, byX);
        double d = closest(0, n);
        if (d < 10000) printf("%.4f\n", d);
        else puts("INFINITY");
    }
    return 0;
}
