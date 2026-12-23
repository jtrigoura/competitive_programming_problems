// UVa 11631 - Dark Roads
// The savings are the total road length minus the minimum spanning tree, found with Kruskal.
#include <bits/stdc++.h>
using namespace std;

vector<int> parent_;

int find(int x) {
    while (parent_[x] != x) x = parent_[x] = parent_[parent_[x]];
    return x;
}

int main() {
    int m, n;
    while (scanf("%d %d", &m, &n) == 2 && (m || n)) {
        vector<array<int, 3>> roads(n);
        for (auto& r : roads) scanf("%d %d %d", &r[1], &r[2], &r[0]);
        sort(roads.begin(), roads.end());
        parent_.resize(m);
        iota(parent_.begin(), parent_.end(), 0);
        long long saved = 0;
        for (auto& r : roads) {
            int x = find(r[1]), y = find(r[2]);
            if (x == y) saved += r[0];
            else parent_[x] = y;
        }
        printf("%lld\n", saved);
    }
}
