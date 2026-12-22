// UVa 10104 - Euclid Problem
// Extended Euclid, which already gives the pair with the smallest |X| + |Y|.
#include <bits/stdc++.h>
using namespace std;

int extendedGcd(int a, int b, int& x, int& y) {
    if (b == 0) {
        x = 1;
        y = 0;
        return a;
    }
    int x1, y1;
    int d = extendedGcd(b, a % b, x1, y1);
    x = y1;
    y = x1 - a / b * y1;
    return d;
}

int main() {
    int a, b, x, y;
    while (scanf("%d %d", &a, &b) == 2) {
        int d = extendedGcd(a, b, x, y);
        printf("%d %d %d\n", x, y, d);
    }
}
