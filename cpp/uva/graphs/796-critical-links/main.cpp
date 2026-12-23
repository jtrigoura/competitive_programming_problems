// UVa 796 - Critical Links
// Find bridges with Tarjan's low-link values, then print them in sorted order.
#include <bits/stdc++.h>
using namespace std;

vector<vector<int>> adj;
vector<int> num, low;
vector<pair<int, int>> bridges;
int timer_;

void dfs(int u, int parent) {
    num[u] = low[u] = ++timer_;
    for (int v : adj[u]) {
        if (!num[v]) {
            dfs(v, u);
            low[u] = min(low[u], low[v]);
            if (low[v] > num[u]) bridges.push_back({min(u, v), max(u, v)});
        } else if (v != parent) {
            low[u] = min(low[u], num[v]);
        }
    }
}

int main() {
    int n;
    while (scanf("%d", &n) == 1) {
        adj.assign(n, vector<int>());
        num.assign(n, 0);
        low.assign(n, 0);
        bridges.clear();
        timer_ = 0;
        for (int i = 0; i < n; i++) {
            int u, k, v;
            scanf("%d (%d)", &u, &k);
            while (k--) {
                scanf("%d", &v);
                adj[u].push_back(v);
            }
        }
        for (int u = 0; u < n; u++)
            if (!num[u]) dfs(u, -1);
        sort(bridges.begin(), bridges.end());
        printf("%d critical links\n", (int)bridges.size());
        for (auto& b : bridges) printf("%d - %d\n", b.first, b.second);
        puts("");
    }
}
