// UVa 10341 - Solve It
// The function never increases on [0, 1], so check the signs at both ends and bisect.
import java.io.*;

public class Main {
    static final StreamTokenizer in = new StreamTokenizer(new BufferedReader(new InputStreamReader(System.in)));

    static boolean hasNext() throws IOException {
        boolean more = in.nextToken() != StreamTokenizer.TT_EOF;
        in.pushBack();
        return more;
    }

    static int nextInt() throws IOException {
        in.nextToken();
        return (int) in.nval;
    }

    static int p, q, r, s, t, u;

    static double f(double x) {
        return p * Math.exp(-x) + q * Math.sin(x) + r * Math.cos(x) + s * Math.tan(x) + t * x * x + u;
    }

    public static void main(String[] args) throws IOException {
        while (hasNext()) {
            p = nextInt();
            q = nextInt();
            r = nextInt();
            s = nextInt();
            t = nextInt();
            u = nextInt();
            if (f(0) < -1e-9 || f(1) > 1e-9) {
                System.out.println("No solution");
                continue;
            }
            double lo = 0, hi = 1;
            for (int i = 0; i < 60; i++) {
                double mid = (lo + hi) / 2;
                if (f(mid) > 0) lo = mid;
                else hi = mid;
            }
            System.out.printf("%.4f%n", hi);
        }
    }
}
