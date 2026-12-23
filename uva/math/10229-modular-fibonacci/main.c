// UVa 10229 - Modular Fibonacci
// Raise the Fibonacci matrix to the n-th power, with every product taken modulo 2^m.
#include <stdio.h>

typedef struct {
    long long at[2][2];
} Matrix;

Matrix multiply(Matrix a, Matrix b, long long mod) {
    Matrix c;
    for (int i = 0; i < 2; i++)
        for (int j = 0; j < 2; j++)
            c.at[i][j] = (a.at[i][0] * b.at[0][j] + a.at[i][1] * b.at[1][j]) % mod;
    return c;
}

int main(void) {
    long long n;
    int m;
    while (scanf("%lld %d", &n, &m) == 2) {
        long long mod = 1LL << m;
        Matrix result = {{{1, 0}, {0, 1}}}, base = {{{1, 1}, {1, 0}}};
        for (; n > 0; n /= 2) {
            if (n & 1) result = multiply(result, base, mod);
            base = multiply(base, base, mod);
        }
        printf("%lld\n", result.at[0][1] % mod);
    }
    return 0;
}
