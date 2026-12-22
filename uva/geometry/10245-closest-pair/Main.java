// UVa 10245 - The Closest Pair Problem
// Divide and conquer on x, merging by y so the strip check stays linear. O(n log n).
import java.io.*;
import java.util.*;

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

    static double nextDouble() throws IOException {
        in.nextToken();
        return in.nval;
    }

    static double[][] p, buffer;

    /** Returns the smallest distance in [l, r) and leaves that range sorted by y. */
    static double closest(int l, int r) {
        if (r - l < 2) return Double.MAX_VALUE;
        int m = (l + r) / 2;
        double midX = p[m][0];
        double best = Math.min(closest(l, m), closest(m, r));
        for (int i = l, j = m, k = l; k < r; k++)
            buffer[k] = j == r || (i < m && p[i][1] <= p[j][1]) ? p[i++] : p[j++];
        System.arraycopy(buffer, l, p, l, r - l);
        double[][] strip = new double[r - l][];
        int size = 0;
        for (int i = l; i < r; i++) {
            if (Math.abs(p[i][0] - midX) >= best) continue;
            for (int j = size - 1; j >= 0 && p[i][1] - strip[j][1] < best; j--) {
                double dx = p[i][0] - strip[j][0], dy = p[i][1] - strip[j][1];
                best = Math.min(best, Math.sqrt(dx * dx + dy * dy));
            }
            strip[size++] = p[i];
        }
        return best;
    }

    public static void main(String[] args) throws IOException {
        int n;
        while (hasNext() && (n = nextInt()) != 0) {
            p = new double[n][2];
            buffer = new double[n][];
            for (double[] q : p) {
                q[0] = nextDouble();
                q[1] = nextDouble();
            }
            Arrays.sort(p, (a, b) -> Double.compare(a[0], b[0]));
            double d = closest(0, n);
            if (d < 10000) System.out.printf("%.4f%n", d);
            else System.out.println("INFINITY");
        }
    }
}
