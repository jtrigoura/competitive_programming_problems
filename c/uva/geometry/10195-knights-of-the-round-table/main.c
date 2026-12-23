// UVa 10195 - The Knights Of The Round Table
// Radius of the inscribed circle: the area from Heron's formula divided by the semiperimeter.
#include <math.h>
#include <stdio.h>

int main(void) {
    double a, b, c;
    while (scanf("%lf %lf %lf", &a, &b, &c) == 3) {
        double s = (a + b + c) / 2;
        double area = sqrt(fmax(0.0, s * (s - a) * (s - b) * (s - c)));
        printf("The radius of the round table is: %.3f\n", s > 0 ? area / s : 0.0);
    }
    return 0;
}
