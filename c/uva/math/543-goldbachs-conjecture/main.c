// UVa 543 - Goldbach's Conjecture
// Sieve the primes, then take the smallest odd prime a for which n - a is also prime.
#include <stdbool.h>
#include <stdio.h>

#define MAX 1000000

bool composite[MAX + 1];

int main(void) {
    for (int i = 2; i * i <= MAX; i++)
        if (!composite[i])
            for (int j = i * i; j <= MAX; j += i) composite[j] = true;
    int n;
    while (scanf("%d", &n) == 1 && n) {
        int a = 3;
        while (a <= n / 2 && (composite[a] || composite[n - a])) a += 2;
        if (a <= n / 2) printf("%d = %d + %d\n", n, a, n - a);
        else puts("Goldbach's conjecture is wrong.");
    }
    return 0;
}
