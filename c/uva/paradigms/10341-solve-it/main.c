// UVa 10341 - Solve It
// The function never increases on [0, 1], so check the signs at both ends and bisect.
#include <math.h>
#include <stdio.h>

double p, q, r, s, t, u;

double f(double x) {
    return p * exp(-x) + q * sin(x) + r * cos(x) + s * tan(x) + t * x * x + u;
}

int main(void) {
    while (scanf("%lf %lf %lf %lf %lf %lf", &p, &q, &r, &s, &t, &u) == 6) {
        if (f(0) < -1e-9 || f(1) > 1e-9) {
            puts("No solution");
            continue;
        }
        double lo = 0, hi = 1;
        for (int i = 0; i < 60; i++) {
            double mid = (lo + hi) / 2;
            if (f(mid) > 0) lo = mid;
            else hi = mid;
        }
        printf("%.4f\n", hi);
    }
    return 0;
}
