// UVa 821 - Page Hopping
// Floyd-Warshall for all pairs, then average the distances between the pages in use.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int a, b, tc = 0;
    while (scanf("%d %d", &a, &b) == 2 && (a || b)) {
        const int N = 101, INF = 1e6;
        vector<vector<int>> d(N, vector<int>(N, INF));
        set<int> pages;
        do {
            d[a][b] = 1;
            pages.insert(a);
            pages.insert(b);
        } while (scanf("%d %d", &a, &b) == 2 && (a || b));
        for (int k : pages)
            for (int i : pages)
                for (int j : pages) d[i][j] = min(d[i][j], d[i][k] + d[k][j]);
        int total = 0, n = pages.size();
        for (int i : pages)
            for (int j : pages)
                if (i != j) total += d[i][j];
        printf("Case %d: average length between pages = %.3f clicks\n", ++tc,
               (double)total / (n * (n - 1)));
    }
}
