// UVa 12532 - Interval Product
// Only the sign matters, so keep a segment tree of -1, 0 and 1 with products in the inner nodes.
#include <bits/stdc++.h>
using namespace std;

int sign(int x) { return (x > 0) - (x < 0); }

int main() {
    int n, k;
    while (scanf("%d %d", &n, &k) == 2) {
        vector<int> t(2 * n, 1);
        for (int i = 0; i < n; i++) {
            int x;
            scanf("%d", &x);
            t[n + i] = sign(x);
        }
        for (int i = n - 1; i > 0; i--) t[i] = t[2 * i] * t[2 * i + 1];
        string out;
        while (k--) {
            char c;
            int a, b;
            scanf(" %c %d %d", &c, &a, &b);
            if (c == 'C') {
                int p = a - 1 + n;
                t[p] = sign(b);
                for (p /= 2; p >= 1; p /= 2) t[p] = t[2 * p] * t[2 * p + 1];
            } else {
                int res = 1;
                for (int l = a - 1 + n, r = b + n; l < r; l /= 2, r /= 2) {
                    if (l & 1) res *= t[l++];
                    if (r & 1) res *= t[--r];
                }
                out += res > 0 ? '+' : res < 0 ? '-' : '0';
            }
        }
        puts(out.c_str());
    }
}
