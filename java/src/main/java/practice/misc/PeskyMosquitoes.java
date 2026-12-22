package practice.misc;

/** Catch as many mosquitoes as possible with one round bowl. O(n^3). */
public final class PeskyMosquitoes {

    private static final double EPS = 1e-7;

    private PeskyMosquitoes() {}

    /** The most points that fit in a circle with the given diameter. Each point is {x, y}. */
    public static int mostCaught(double[][] points, double diameter) {
        double r = diameter / 2;
        int best = 0;
        for (double[] a : points) {
            best = Math.max(best, inside(points, a[0], a[1], r));
            for (double[] b : points) {
                // An optimal circle can be moved until two points lie on its edge.
                double dx = b[0] - a[0];
                double dy = b[1] - a[1];
                double d = Math.hypot(dx, dy);
                if (d < EPS || d > diameter + EPS) {
                    continue;
                }
                double h = Math.sqrt(Math.max(0, r * r - d * d / 4)) / d;
                best = Math.max(best, inside(points,
                        (a[0] + b[0]) / 2 - dy * h, (a[1] + b[1]) / 2 + dx * h, r));
            }
        }
        return best;
    }

    private static int inside(double[][] points, double x, double y, double r) {
        int count = 0;
        for (double[] p : points) {
            if (Math.hypot(p[0] - x, p[1] - y) <= r + EPS) {
                count++;
            }
        }
        return count;
    }
}
