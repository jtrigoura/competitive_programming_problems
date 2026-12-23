// UVa 410 - Station Balance
// Greedy. Pad with empty specimens up to 2C, sort by mass, then pair the lightest with the
// heaviest.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int c, s, tc = 0;
    while (scanf("%d %d", &c, &s) == 2) {
        vector<pair<int, int>> a(2 * c);  // (mass, position in the input)
        double total = 0;
        for (int i = 0; i < 2 * c; i++) {
            int mass = 0;
            if (i < s) scanf("%d", &mass);
            a[i] = {mass, i};
            total += mass;
        }
        vector<int> mass(2 * c);
        for (auto& p : a) mass[p.second] = p.first;
        sort(a.begin(), a.end());
        vector<pair<int, int>> chambers;
        for (int i = 0; i < c; i++)
            chambers.push_back(minmax({a[i].second, a[2 * c - 1 - i].second}));
        sort(chambers.begin(), chambers.end());

        printf("Set #%d\n", ++tc);
        double avg = total / c, imbalance = 0;
        for (int i = 0; i < c; i++) {
            int x = chambers[i].first, y = chambers[i].second;
            printf(" %d:", i);
            if (x < s) printf(" %d", mass[x]);
            if (y < s) printf(" %d", mass[y]);
            puts("");
            imbalance += fabs(mass[x] + mass[y] - avg);
        }
        printf("IMBALANCE = %.5f\n\n", imbalance);
    }
}
