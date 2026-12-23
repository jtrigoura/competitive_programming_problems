// UVa 495 - Fibonacci Freeze
// Precompute the first 5000 Fibonacci numbers with big integers. The C and C++ versions store 18
// digits per limb.
#include <bits/stdc++.h>
using namespace std;

const long long BASE = 1000000000000000000LL;
typedef vector<long long> Big;  // least significant limb first

Big add(const Big& a, const Big& b) {  // expects b to be at least as long as a
    Big c(b);
    long long carry = 0;
    for (size_t i = 0; i < c.size(); i++) {
        c[i] += carry + (i < a.size() ? a[i] : 0);
        carry = c[i] >= BASE;
        if (carry) c[i] -= BASE;
    }
    if (carry) c.push_back(1);
    return c;
}

int main() {
    vector<Big> fib(5001);
    fib[0] = Big(1, 0);
    fib[1] = Big(1, 1);
    for (int i = 2; i <= 5000; i++) fib[i] = add(fib[i - 2], fib[i - 1]);
    int n;
    while (scanf("%d", &n) == 1) {
        printf("The Fibonacci number for %d is %lld", n, fib[n].back());
        for (int i = (int)fib[n].size() - 2; i >= 0; i--) printf("%018lld", fib[n][i]);
        puts("");
    }
}
