// UVa 495 - Fibonacci Freeze
// Precompute the first 5000 Fibonacci numbers with big integers. The C and C++ versions store 18
// digits per limb.
#include <stdio.h>

#define MAX 5000
#define LIMBS 60  // the 5000th number has 1045 digits
#define BASE 1000000000000000000LL

long long fib[MAX + 1][LIMBS];  // least significant limb first
int size[MAX + 1];

int main(void) {
    fib[1][0] = 1;
    size[0] = size[1] = 1;
    for (int i = 2; i <= MAX; i++) {
        long long carry = 0;
        size[i] = size[i - 1];
        for (int k = 0; k < size[i]; k++) {
            fib[i][k] = fib[i - 2][k] + fib[i - 1][k] + carry;
            carry = fib[i][k] >= BASE;
            if (carry) fib[i][k] -= BASE;
        }
        if (carry) fib[i][size[i]++] = 1;
    }
    int n;
    while (scanf("%d", &n) == 1) {
        printf("The Fibonacci number for %d is %lld", n, fib[n][size[n] - 1]);
        for (int k = size[n] - 2; k >= 0; k--) printf("%018lld", fib[n][k]);
        puts("");
    }
    return 0;
}
