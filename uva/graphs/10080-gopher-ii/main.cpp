// UVa 10080 - Gopher II
// Bipartite matching between gophers and the holes they can reach in time, with augmenting paths.
#include <bits/stdc++.h>
using namespace std;

vector<vector<int>> adj;
vector<int> owner;
vector<bool> tried;

bool augment(int g) {
    for (int h : adj[g]) {
        if (tried[h]) continue;
        tried[h] = true;
        if (owner[h] < 0 || augment(owner[h])) {
            owner[h] = g;
            return true;
        }
    }
    return false;
}

int main() {
    int n, m, s, v;
    while (scanf("%d %d %d %d", &n, &m, &s, &v) == 4) {
        vector<pair<double, double>> gopher(n), hole(m);
        for (auto& p : gopher) scanf("%lf %lf", &p.first, &p.second);
        for (auto& p : hole) scanf("%lf %lf", &p.first, &p.second);
        adj.assign(n, vector<int>());
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++) {
                double dx = gopher[i].first - hole[j].first, dy = gopher[i].second - hole[j].second;
                if (sqrt(dx * dx + dy * dy) <= s * v + 1e-9) adj[i].push_back(j);
            }
        owner.assign(m, -1);
        int saved = 0;
        for (int i = 0; i < n; i++) {
            tried.assign(m, false);
            saved += augment(i);
        }
        printf("%d\n", n - saved);
    }
}
