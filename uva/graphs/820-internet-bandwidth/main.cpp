// UVa 820 - Internet Bandwidth
// Maximum flow with Edmonds-Karp. Each link adds capacity in both directions.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, tc = 0;
    while (scanf("%d", &n) == 1 && n) {
        int s, t, c;
        scanf("%d %d %d", &s, &t, &c);
        vector<vector<int>> cap(n + 1, vector<int>(n + 1, 0));
        while (c--) {
            int a, b, w;
            scanf("%d %d %d", &a, &b, &w);
            cap[a][b] += w;
            cap[b][a] += w;
        }
        int flow = 0;
        while (true) {
            vector<int> parent(n + 1, 0);
            parent[s] = s;
            queue<int> q;
            q.push(s);
            while (!q.empty() && !parent[t]) {
                int u = q.front();
                q.pop();
                for (int v = 1; v <= n; v++)
                    if (!parent[v] && cap[u][v] > 0) {
                        parent[v] = u;
                        q.push(v);
                    }
            }
            if (!parent[t]) break;
            int push = INT_MAX;
            for (int v = t; v != s; v = parent[v]) push = min(push, cap[parent[v]][v]);
            for (int v = t; v != s; v = parent[v]) {
                cap[parent[v]][v] -= push;
                cap[v][parent[v]] += push;
            }
            flow += push;
        }
        printf("Network %d\nThe bandwidth is %d.\n\n", ++tc, flow);
    }
}
