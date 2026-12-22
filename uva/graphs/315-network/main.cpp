// UVa 315 - Network
// Count articulation points with Tarjan's low-link values.
#include <bits/stdc++.h>
using namespace std;

vector<vector<int>> adj;
vector<int> num, low;
vector<bool> critical;
int timer_;

void dfs(int u, int parent) {
    num[u] = low[u] = ++timer_;
    int children = 0;
    for (int v : adj[u]) {
        if (!num[v]) {
            children++;
            dfs(v, u);
            low[u] = min(low[u], low[v]);
            if (parent && low[v] >= num[u]) critical[u] = true;
        } else if (v != parent) {
            low[u] = min(low[u], num[v]);
        }
    }
    if (!parent && children > 1) critical[u] = true;
}

int main() {
    string line;
    int n;
    while (getline(cin, line) && (n = atoi(line.c_str())) != 0) {
        adj.assign(n + 1, vector<int>());
        num.assign(n + 1, 0);
        low.assign(n + 1, 0);
        critical.assign(n + 1, false);
        timer_ = 0;
        while (getline(cin, line)) {
            stringstream ss(line);
            int u, v;
            if (!(ss >> u) || u == 0) break;
            while (ss >> v) {
                adj[u].push_back(v);
                adj[v].push_back(u);
            }
        }
        for (int u = 1; u <= n; u++)
            if (!num[u]) dfs(u, 0);
        cout << count(critical.begin(), critical.end(), true) << '\n';
    }
}
