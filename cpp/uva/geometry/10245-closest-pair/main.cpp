// UVa 10245 - The Closest Pair Problem
// Divide and conquer on x, merging by y so the strip check stays linear. O(n log n).
#include <bits/stdc++.h>
using namespace std;

typedef pair<double, double> Point;
vector<Point> p, buffer_;

bool byY(const Point& a, const Point& b) { return a.second < b.second; }

// Returns the smallest distance in [l, r) and leaves that range sorted by y.
double closest(int l, int r) {
    if (r - l < 2) return 1e18;
    int m = (l + r) / 2;
    double midX = p[m].first;
    double best = min(closest(l, m), closest(m, r));
    merge(p.begin() + l, p.begin() + m, p.begin() + m, p.begin() + r, buffer_.begin(), byY);
    copy(buffer_.begin(), buffer_.begin() + (r - l), p.begin() + l);
    vector<Point> strip;
    for (int i = l; i < r; i++) {
        if (fabs(p[i].first - midX) >= best) continue;
        for (int j = (int)strip.size() - 1; j >= 0 && p[i].second - strip[j].second < best; j--)
            best = min(best, hypot(p[i].first - strip[j].first, p[i].second - strip[j].second));
        strip.push_back(p[i]);
    }
    return best;
}

int main() {
    int n;
    while (scanf("%d", &n) == 1 && n) {
        p.resize(n);
        buffer_.resize(n);
        for (auto& q : p) scanf("%lf %lf", &q.first, &q.second);
        sort(p.begin(), p.end());
        double d = closest(0, n);
        if (d < 10000) printf("%.4f\n", d);
        else puts("INFINITY");
    }
}
