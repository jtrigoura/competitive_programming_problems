// UVa 11402 - Ahoy, Pirates!
// Segment tree with lazy propagation. Pending operations are 0 = none, 1 = set, 2 = clear, 3 =
// flip.
#include <bits/stdc++.h>
using namespace std;

const int MAXN = 1 << 21;
int sum_[MAXN], lazy_[MAXN];
string land;

void apply(int node, int len, int op) {
    if (op == 1) { sum_[node] = len; lazy_[node] = 1; }
    else if (op == 2) { sum_[node] = 0; lazy_[node] = 2; }
    else if (op == 3) { sum_[node] = len - sum_[node]; lazy_[node] = 3 - lazy_[node]; }
}

void push(int node, int l, int r) {
    if (l == r || !lazy_[node]) return;
    int m = (l + r) / 2;
    apply(2 * node, m - l + 1, lazy_[node]);
    apply(2 * node + 1, r - m, lazy_[node]);
    lazy_[node] = 0;
}

void build(int node, int l, int r) {
    lazy_[node] = 0;
    if (l == r) { sum_[node] = land[l] - '0'; return; }
    int m = (l + r) / 2;
    build(2 * node, l, m);
    build(2 * node + 1, m + 1, r);
    sum_[node] = sum_[2 * node] + sum_[2 * node + 1];
}

void update(int node, int l, int r, int a, int b, int op) {
    if (b < l || r < a) return;
    if (a <= l && r <= b) { apply(node, r - l + 1, op); return; }
    push(node, l, r);
    int m = (l + r) / 2;
    update(2 * node, l, m, a, b, op);
    update(2 * node + 1, m + 1, r, a, b, op);
    sum_[node] = sum_[2 * node] + sum_[2 * node + 1];
}

int query(int node, int l, int r, int a, int b) {
    if (b < l || r < a) return 0;
    if (a <= l && r <= b) return sum_[node];
    push(node, l, r);
    int m = (l + r) / 2;
    return query(2 * node, l, m, a, b) + query(2 * node + 1, m + 1, r, a, b);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int tests;
    cin >> tests;
    for (int tc = 1; tc <= tests; tc++) {
        int m;
        cin >> m;
        land.clear();
        while (m--) {
            int times;
            string s;
            cin >> times >> s;
            while (times--) land += s;
        }
        int n = land.size(), q, asked = 0;
        build(1, 0, n - 1);
        cout << "Case " << tc << ":\n";
        cin >> q;
        while (q--) {
            char c;
            int a, b;
            cin >> c >> a >> b;
            if (c == 'S') cout << 'Q' << ++asked << ": " << query(1, 0, n - 1, a, b) << '\n';
            else update(1, 0, n - 1, a, b, c == 'F' ? 1 : c == 'E' ? 2 : 3);
        }
    }
}
