// UVa 10065 - Useless Tile Packers
// Compare the area of the polygon with the area of its convex hull (Andrew's monotone chain).
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAXN 101

typedef struct {
    int x, y;
} Point;

int cross(Point o, Point a, Point b) {
    return (a.x - o.x) * (b.y - o.y) - (a.y - o.y) * (b.x - o.x);
}

int twiceArea(const Point *p, int n) {
    int sum = 0;
    for (int i = 0; i < n; i++) sum += cross((Point){0, 0}, p[i], p[(i + 1) % n]);
    return abs(sum);
}

int byX(const void *a, const void *b) {
    const Point *p = a, *q = b;
    return p->x != q->x ? p->x - q->x : p->y - q->y;
}

// Sorts p, writes its hull to h and returns the number of corners.
int convexHull(Point *p, int n, Point *h) {
    qsort(p, n, sizeof *p, byX);
    int k = 0;
    for (int i = 0; i < n; i++) {
        while (k >= 2 && cross(h[k - 2], h[k - 1], p[i]) <= 0) k--;
        h[k++] = p[i];
    }
    for (int i = n - 2, lower = k + 1; i >= 0; i--) {
        while (k >= lower && cross(h[k - 2], h[k - 1], p[i]) <= 0) k--;
        h[k++] = p[i];
    }
    return k - 1;
}

int main(void) {
    int n, tc = 0;
    while (scanf("%d", &n) == 1 && n) {
        Point p[MAXN], hull[2 * MAXN];
        for (int i = 0; i < n; i++) scanf("%d %d", &p[i].x, &p[i].y);
        double tile = twiceArea(p, n);
        int corners = convexHull(p, n, hull);
        double box = twiceArea(hull, corners);
        printf("Tile #%d\nWasted Space = %.2f %%\n\n", ++tc, 100 * (box - tile) / box);
    }
    return 0;
}
