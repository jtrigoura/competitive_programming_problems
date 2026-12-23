// UVa 191 - Intersection
// The rectangle is solid, so the segment hits it if an endpoint is inside or if it crosses either
// diagonal.
import java.io.*;

public class Main {
    static final StreamTokenizer in = new StreamTokenizer(new BufferedReader(new InputStreamReader(System.in)));

    static int nextInt() throws IOException {
        in.nextToken();
        return (int) in.nval;
    }

    static int side(long[] a, long[] b, long[] c) {
        return Long.signum((b[0] - a[0]) * (c[1] - a[1]) - (b[1] - a[1]) * (c[0] - a[0]));
    }

    static boolean inBox(long[] a, long[] b, long[] p) {
        return Math.min(a[0], b[0]) <= p[0] && p[0] <= Math.max(a[0], b[0])
                && Math.min(a[1], b[1]) <= p[1] && p[1] <= Math.max(a[1], b[1]);
    }

    static boolean intersect(long[] a, long[] b, long[] c, long[] d) {
        int s1 = side(a, b, c), s2 = side(a, b, d), s3 = side(c, d, a), s4 = side(c, d, b);
        if (s1 * s2 < 0 && s3 * s4 < 0) return true;
        return (s1 == 0 && inBox(a, b, c)) || (s2 == 0 && inBox(a, b, d))
                || (s3 == 0 && inBox(c, d, a)) || (s4 == 0 && inBox(c, d, b));
    }

    static long[] readPoint() throws IOException {
        return new long[] {nextInt(), nextInt()};
    }

    public static void main(String[] args) throws IOException {
        int tests = nextInt();
        while (tests-- > 0) {
            long[] a = readPoint(), b = readPoint(), p = readPoint(), q = readPoint();
            boolean hit = inBox(p, q, a) || inBox(p, q, b) || intersect(a, b, p, q)
                    || intersect(a, b, new long[] {p[0], q[1]}, new long[] {q[0], p[1]});
            System.out.println(hit ? "T" : "F");
        }
    }
}
