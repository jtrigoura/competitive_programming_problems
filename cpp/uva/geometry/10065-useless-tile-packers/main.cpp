// UVa 10065 - Useless Tile Packers
// Compare the area of the polygon with the area of its convex hull (Andrew's monotone chain).
#include <bits/stdc++.h>
using namespace std;

typedef pair<int, int> Point;

int cross(Point o, Point a, Point b) {
    return (a.first - o.first) * (b.second - o.second) - (a.second - o.second) * (b.first - o.first);
}

int twiceArea(const vector<Point>& p) {
    int sum = 0;
    for (size_t i = 0; i < p.size(); i++) sum += cross(Point(0, 0), p[i], p[(i + 1) % p.size()]);
    return abs(sum);
}

vector<Point> convexHull(vector<Point> p) {
    sort(p.begin(), p.end());
    int n = p.size(), k = 0;
    vector<Point> h(2 * n);
    for (int i = 0; i < n; i++) {
        while (k >= 2 && cross(h[k - 2], h[k - 1], p[i]) <= 0) k--;
        h[k++] = p[i];
    }
    for (int i = n - 2, lower = k + 1; i >= 0; i--) {
        while (k >= lower && cross(h[k - 2], h[k - 1], p[i]) <= 0) k--;
        h[k++] = p[i];
    }
    h.resize(k - 1);
    return h;
}

int main() {
    int n, tc = 0;
    while (scanf("%d", &n) == 1 && n) {
        vector<Point> p(n);
        for (auto& q : p) scanf("%d %d", &q.first, &q.second);
        double tile = twiceArea(p), box = twiceArea(convexHull(p));
        printf("Tile #%d\nWasted Space = %.2f %%\n\n", ++tc, 100 * (box - tile) / box);
    }
}
