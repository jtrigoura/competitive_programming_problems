// UVa 11504 - Dominos
// Order the tiles by DFS finish time, then knock them over from the last finished to the first.
// Every new start is a source component.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int tests;
    scanf("%d", &tests);
    while (tests--) {
        int n, m;
        scanf("%d %d", &n, &m);
        vector<vector<int>> adj(n + 1);
        while (m--) {
            int x, y;
            scanf("%d %d", &x, &y);
            adj[x].push_back(y);
        }
        vector<int> order;
        vector<char> seen(n + 1, 0);
        vector<size_t> next(n + 1, 0);
        for (int s = 1; s <= n; s++) {
            if (seen[s]) continue;
            vector<int> st(1, s);
            seen[s] = 1;
            while (!st.empty()) {
                int u = st.back();
                if (next[u] == adj[u].size()) {
                    order.push_back(u);
                    st.pop_back();
                    continue;
                }
                int v = adj[u][next[u]++];
                if (!seen[v]) {
                    seen[v] = 1;
                    st.push_back(v);
                }
            }
        }
        fill(seen.begin(), seen.end(), 0);
        int pushes = 0;
        for (int i = n - 1; i >= 0; i--) {
            if (seen[order[i]]) continue;
            pushes++;
            vector<int> st(1, order[i]);
            seen[order[i]] = 1;
            while (!st.empty()) {
                int u = st.back();
                st.pop_back();
                for (int v : adj[u])
                    if (!seen[v]) {
                        seen[v] = 1;
                        st.push_back(v);
                    }
            }
        }
        printf("%d\n", pushes);
    }
}
