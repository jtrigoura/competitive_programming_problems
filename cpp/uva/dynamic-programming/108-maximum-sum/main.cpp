// UVa 108 - Maximum Sum
// Fix a pair of rows, squash the rows between them into column sums, and run Kadane. O(n^3).
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    while (scanf("%d", &n) == 1) {
        vector<vector<int>> a(n, vector<int>(n));
        for (auto& row : a)
            for (int& x : row) scanf("%d", &x);
        int best = INT_MIN;
        for (int top = 0; top < n; top++) {
            vector<int> col(n, 0);
            for (int bottom = top; bottom < n; bottom++) {
                int run = 0;
                for (int c = 0; c < n; c++) {
                    col[c] += a[bottom][c];
                    run = max(run, 0) + col[c];
                    best = max(best, run);
                }
            }
        }
        printf("%d\n", best);
    }
}
