// UVa 11235 - Frequent Values
// The array is sorted, so equal values form runs. Handle the two partial runs directly and use a
// sparse table over the full runs between them.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, q;
    while (scanf("%d", &n) == 1 && n) {
        scanf("%d", &q);
        vector<int> run(n), start, len;
        int prev = 0;
        for (int i = 0; i < n; i++) {
            int x;
            scanf("%d", &x);
            if (i == 0 || x != prev) { start.push_back(i); len.push_back(0); }
            len.back()++;
            run[i] = start.size() - 1;
            prev = x;
        }
        vector<vector<int>> best(1, len);
        int runs = len.size();
        for (int k = 1; (1 << k) <= runs; k++) {
            best.push_back(vector<int>(runs));
            for (int i = 0; i + (1 << k) <= runs; i++)
                best[k][i] = max(best[k - 1][i], best[k - 1][i + (1 << (k - 1))]);
        }
        while (q--) {
            int a, b;
            scanf("%d %d", &a, &b);
            a--; b--;
            int ra = run[a], rb = run[b], ans;
            if (ra == rb) {
                ans = b - a + 1;
            } else {
                ans = max(start[ra + 1] - a, b - start[rb] + 1);
                int l = ra + 1, r = rb - 1;
                if (l <= r) {
                    int k = 31 - __builtin_clz(r - l + 1);
                    ans = max(ans, max(best[k][l], best[k][r - (1 << k) + 1]));
                }
            }
            printf("%d\n", ans);
        }
    }
}
