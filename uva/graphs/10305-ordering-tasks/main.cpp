// UVa 10305 - Ordering Tasks
// Topological sort with Kahn's algorithm. Any valid order is accepted.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    while (scanf("%d %d", &n, &m) == 2 && (n || m)) {
        vector<vector<int>> adj(n + 1);
        vector<int> indeg(n + 1, 0), order;
        while (m--) {
            int a, b;
            scanf("%d %d", &a, &b);
            adj[a].push_back(b);
            indeg[b]++;
        }
        for (int u = 1; u <= n; u++)
            if (!indeg[u]) order.push_back(u);
        for (size_t i = 0; i < order.size(); i++) {
            int u = order[i];
            for (int v : adj[u])
                if (--indeg[v] == 0) order.push_back(v);
        }
        for (size_t i = 0; i < order.size(); i++) printf(i ? " %d" : "%d", order[i]);
        puts("");
    }
}
