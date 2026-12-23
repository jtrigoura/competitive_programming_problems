// UVa 11402 - Ahoy, Pirates!
// Segment tree with lazy propagation. Pending operations are 0 = none, 1 = set, 2 = clear, 3 =
// flip.
#include <stdio.h>
#include <string.h>

#define MAXN 1024001

int sum[1 << 21];
char lazy[1 << 21], land[MAXN];

void apply(int node, int len, int op) {
    if (op == 1) {
        sum[node] = len;
        lazy[node] = 1;
    } else if (op == 2) {
        sum[node] = 0;
        lazy[node] = 2;
    } else if (op == 3) {
        sum[node] = len - sum[node];
        lazy[node] = 3 - lazy[node];
    }
}

void push(int node, int l, int r) {
    if (l == r || !lazy[node]) return;
    int m = (l + r) / 2;
    apply(2 * node, m - l + 1, lazy[node]);
    apply(2 * node + 1, r - m, lazy[node]);
    lazy[node] = 0;
}

void build(int node, int l, int r) {
    lazy[node] = 0;
    if (l == r) {
        sum[node] = land[l] - '0';
        return;
    }
    int m = (l + r) / 2;
    build(2 * node, l, m);
    build(2 * node + 1, m + 1, r);
    sum[node] = sum[2 * node] + sum[2 * node + 1];
}

void update(int node, int l, int r, int a, int b, int op) {
    if (b < l || r < a) return;
    if (a <= l && r <= b) {
        apply(node, r - l + 1, op);
        return;
    }
    push(node, l, r);
    int m = (l + r) / 2;
    update(2 * node, l, m, a, b, op);
    update(2 * node + 1, m + 1, r, a, b, op);
    sum[node] = sum[2 * node] + sum[2 * node + 1];
}

int query(int node, int l, int r, int a, int b) {
    if (b < l || r < a) return 0;
    if (a <= l && r <= b) return sum[node];
    push(node, l, r);
    int m = (l + r) / 2;
    return query(2 * node, l, m, a, b) + query(2 * node + 1, m + 1, r, a, b);
}

int main(void) {
    int tests;
    scanf("%d", &tests);
    for (int tc = 1; tc <= tests; tc++) {
        int m, n = 0, q, asked = 0;
        scanf("%d", &m);
        while (m--) {
            int times;
            char s[64];
            scanf("%d %63s", &times, s);
            int len = strlen(s);
            while (times--) {
                memcpy(land + n, s, len);
                n += len;
            }
        }
        build(1, 0, n - 1);
        printf("Case %d:\n", tc);
        scanf("%d", &q);
        while (q--) {
            char c;
            int a, b;
            scanf(" %c %d %d", &c, &a, &b);
            if (c == 'S') printf("Q%d: %d\n", ++asked, query(1, 0, n - 1, a, b));
            else update(1, 0, n - 1, a, b, c == 'F' ? 1 : c == 'E' ? 2 : 3);
        }
    }
    return 0;
}
