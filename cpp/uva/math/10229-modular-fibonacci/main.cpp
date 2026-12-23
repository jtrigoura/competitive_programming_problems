// UVa 10229 - Modular Fibonacci
// Raise the Fibonacci matrix to the n-th power, with every product taken modulo 2^m.
#include <bits/stdc++.h>
using namespace std;

typedef array<array<long long, 2>, 2> Matrix;

Matrix multiply(const Matrix& a, const Matrix& b, long long mod) {
    Matrix c;
    for (int i = 0; i < 2; i++)
        for (int j = 0; j < 2; j++) c[i][j] = (a[i][0] * b[0][j] + a[i][1] * b[1][j]) % mod;
    return c;
}

int main() {
    long long n;
    int m;
    while (scanf("%lld %d", &n, &m) == 2) {
        long long mod = 1LL << m;
        Matrix result = {{{{1, 0}}, {{0, 1}}}}, base = {{{{1, 1}}, {{1, 0}}}};
        for (; n > 0; n /= 2) {
            if (n & 1) result = multiply(result, base, mod);
            base = multiply(base, base, mod);
        }
        printf("%lld\n", result[0][1] % mod);
    }
}
