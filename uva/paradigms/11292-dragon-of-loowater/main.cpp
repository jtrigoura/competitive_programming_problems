// UVa 11292 - The Dragon of Loowater
// Greedy. Sort both lists and give each head the shortest knight who can still cut it.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    while (scanf("%d %d", &n, &m) == 2 && (n || m)) {
        vector<int> head(n), knight(m);
        for (int& x : head) scanf("%d", &x);
        for (int& x : knight) scanf("%d", &x);
        sort(head.begin(), head.end());
        sort(knight.begin(), knight.end());
        long long cost = 0;
        int done = 0;
        for (int i = 0; i < m && done < n; i++) {
            if (knight[i] >= head[done]) {
                cost += knight[i];
                done++;
            }
        }
        if (done == n) printf("%lld\n", cost);
        else puts("Loowater is doomed!");
    }
}
