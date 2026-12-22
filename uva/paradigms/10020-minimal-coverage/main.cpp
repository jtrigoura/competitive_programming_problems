// UVa 10020 - Minimal Coverage
// Greedy interval covering. From the current point, always take the reachable segment that ends
// furthest right.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int tests;
    scanf("%d", &tests);
    while (tests--) {
        int m, l, r;
        scanf("%d", &m);
        vector<pair<int, int>> seg, chosen;
        while (scanf("%d %d", &l, &r) == 2 && (l || r)) seg.push_back({l, r});
        sort(seg.begin(), seg.end());
        size_t i = 0;
        int covered = 0;
        while (covered < m) {
            pair<int, int> best(0, covered);
            for (; i < seg.size() && seg[i].first <= covered; i++)
                if (seg[i].second > best.second) best = seg[i];
            if (best.second == covered) break;
            chosen.push_back(best);
            covered = best.second;
        }
        if (covered < m) chosen.clear();
        printf("%d\n", (int)chosen.size());
        for (auto& s : chosen) printf("%d %d\n", s.first, s.second);
        if (tests) puts("");
    }
}
