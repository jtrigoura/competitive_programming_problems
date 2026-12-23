// UVa 191 - Intersection
// The rectangle is solid, so the segment hits it if an endpoint is inside or if it crosses either
// diagonal.
#include <stdbool.h>
#include <stdio.h>

typedef struct {
    long long x, y;
} Point;

long long min(long long a, long long b) { return a < b ? a : b; }
long long max(long long a, long long b) { return a > b ? a : b; }

int side(Point a, Point b, Point c) {
    long long cross = (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
    return (cross > 0) - (cross < 0);
}

bool inBox(Point a, Point b, Point p) {
    return min(a.x, b.x) <= p.x && p.x <= max(a.x, b.x) && min(a.y, b.y) <= p.y && p.y <= max(a.y, b.y);
}

bool intersect(Point a, Point b, Point c, Point d) {
    int s1 = side(a, b, c), s2 = side(a, b, d), s3 = side(c, d, a), s4 = side(c, d, b);
    if (s1 * s2 < 0 && s3 * s4 < 0) return true;
    return (s1 == 0 && inBox(a, b, c)) || (s2 == 0 && inBox(a, b, d)) ||
           (s3 == 0 && inBox(c, d, a)) || (s4 == 0 && inBox(c, d, b));
}

int main(void) {
    int tests;
    scanf("%d", &tests);
    while (tests--) {
        Point a, b, p, q;
        scanf("%lld %lld %lld %lld", &a.x, &a.y, &b.x, &b.y);
        scanf("%lld %lld %lld %lld", &p.x, &p.y, &q.x, &q.y);
        bool hit = inBox(p, q, a) || inBox(p, q, b) || intersect(a, b, p, q) ||
                   intersect(a, b, (Point){p.x, q.y}, (Point){q.x, p.y});
        puts(hit ? "T" : "F");
    }
    return 0;
}
