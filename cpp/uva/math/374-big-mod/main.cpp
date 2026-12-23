// UVa 374 - Big Mod
// Modular exponentiation by repeated squaring.
#include <bits/stdc++.h>
using namespace std;

int main() {
    long long b, p, m;
    while (scanf("%lld %lld %lld", &b, &p, &m) == 3) {
        long long result = 1 % m;
        for (b %= m; p > 0; p /= 2) {
            if (p & 1) result = result * b % m;
            b = b * b % m;
        }
        printf("%lld\n", result);
    }
}
