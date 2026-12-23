// UVa 378 - Intersecting Lines
// Cross products tell parallel lines from equal ones. Otherwise solve for the point with
// determinants.
#include <math.h>
#include <stdbool.h>
#include <stdio.h>

int main(void) {
    int n;
    scanf("%d", &n);
    puts("INTERSECTING LINES OUTPUT");
    while (n--) {
        double x1, y1, x2, y2, x3, y3, x4, y4;
        scanf("%lf %lf %lf %lf %lf %lf %lf %lf", &x1, &y1, &x2, &y2, &x3, &y3, &x4, &y4);
        double det = (x2 - x1) * (y4 - y3) - (y2 - y1) * (x4 - x3);
        if (det == 0) {
            bool same = (x2 - x1) * (y3 - y1) == (y2 - y1) * (x3 - x1);
            puts(same ? "LINE" : "NONE");
            continue;
        }
        double t = ((x3 - x1) * (y4 - y3) - (y3 - y1) * (x4 - x3)) / det;
        double x = x1 + t * (x2 - x1), y = y1 + t * (y2 - y1);
        if (fabs(x) < 0.005) x = 0;  // avoid printing -0.00
        if (fabs(y) < 0.005) y = 0;
        printf("POINT %.2f %.2f\n", x, y);
    }
    puts("END OF OUTPUT");
    return 0;
}
