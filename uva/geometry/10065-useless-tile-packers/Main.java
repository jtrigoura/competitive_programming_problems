// UVa 10065 - Useless Tile Packers
// Compare the area of the polygon with the area of its convex hull (Andrew's monotone chain).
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

    static int cross(int[] o, int[] a, int[] b) {
        return (a[0] - o[0]) * (b[1] - o[1]) - (a[1] - o[1]) * (b[0] - o[0]);
    }

    static int twiceArea(int[][] p) {
        int sum = 0;
        int[] origin = {0, 0};
        for (int i = 0; i < p.length; i++) sum += cross(origin, p[i], p[(i + 1) % p.length]);
        return Math.abs(sum);
    }

    static int[][] convexHull(int[][] points) {
        int[][] p = points.clone();
        Arrays.sort(p, (a, b) -> a[0] != b[0] ? a[0] - b[0] : a[1] - b[1]);
        int n = p.length, k = 0;
        int[][] h = new int[2 * n][];
        for (int i = 0; i < n; i++) {
            while (k >= 2 && cross(h[k - 2], h[k - 1], p[i]) <= 0) k--;
            h[k++] = p[i];
        }
        for (int i = n - 2, lower = k + 1; i >= 0; i--) {
            while (k >= lower && cross(h[k - 2], h[k - 1], p[i]) <= 0) k--;
            h[k++] = p[i];
        }
        return Arrays.copyOf(h, k - 1);
    }

    public static void main(String[] args) throws IOException {
        int n, tc = 0;
        while (hasNext() && (n = nextInt()) != 0) {
            int[][] p = new int[n][2];
            for (int[] q : p) {
                q[0] = nextInt();
                q[1] = nextInt();
            }
            double tile = twiceArea(p), box = twiceArea(convexHull(p));
            System.out.printf("Tile #%d%nWasted Space = %.2f %%%n%n", ++tc, 100 * (box - tile) / box);
        }
    }
}
