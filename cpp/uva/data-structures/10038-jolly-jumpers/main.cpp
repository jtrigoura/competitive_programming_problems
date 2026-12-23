// UVa 10038 - Jolly Jumpers
// Mark every absolute difference in a boolean table, then check that 1..n-1 all appear.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    while (cin >> n) {
        vector<bool> seen(n + 1, false);
        int prev, cur;
        cin >> prev;
        for (int i = 1; i < n; i++) {
            cin >> cur;
            int d = abs(cur - prev);
            if (d < n) seen[d] = true;
            prev = cur;
        }
        bool jolly = true;
        for (int d = 1; d < n; d++) jolly = jolly && seen[d];
        puts(jolly ? "Jolly" : "Not jolly");
    }
}
